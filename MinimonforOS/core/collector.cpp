#include "collector.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unistd.h>
#include <dirent.h>
#include <algorithm>
#include <sys/statvfs.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

using namespace std;

CpuStats getCpuStats() {
    ifstream file("/proc/stat");
    string line;
    CpuStats stats{};

    if (getline(file, line)) {
        istringstream iss(line);
        string cpuLabel;
        iss >> cpuLabel;
        if (cpuLabel == "cpu") { 
            iss >> stats.user >> stats.nice >> stats.system >> stats.idle
                >> stats.iowait >> stats.irq >> stats.softirq >> stats.steal;
          
            cout << "Raw CPU stats: user=" << stats.user << ", nice=" << stats.nice
                 << ", system=" << stats.system << ", idle=" << stats.idle
                 << ", iowait=" << stats.iowait << ", irq=" << stats.irq
                 << ", softirq=" << stats.softirq << ", steal=" << stats.steal << endl;
        }
    } else {
        cerr << "Error: Could not read /proc/stat" << endl;
    }

    return stats;
}

double calculateCpuUsage(const CpuStats& prev, const CpuStats& curr, double& userPerc, double& systemPerc, double& idlePerc) {
    long long prevIdle = prev.idle + prev.iowait;
    long long currIdle = curr.idle + curr.iowait;

    long long prevNonIdle = prev.user + prev.nice + prev.system +
                            prev.irq + prev.softirq + prev.steal;
    long long currNonIdle = curr.user + curr.nice + curr.system +
                            curr.irq + curr.softirq + curr.steal;

    long long prevTotal = prevIdle + prevNonIdle;
    long long currTotal = currIdle + currNonIdle;

    double totald = currTotal - prevTotal;
    double idled = currIdle - prevIdle;

    // Sıfıra bölme kontrolü
    if (totald == 0) {
        cout << "Warning: Total CPU time difference is zero, returning 0 usage" << endl;
        userPerc = 0.0;
        systemPerc = 0.0;
        idlePerc = 100.0;
        return 0.0;
    }

    idlePerc = (idled / totald) * 100.0;
    userPerc = ((curr.user - prev.user) / totald) * 100.0;
    systemPerc = ((curr.system - prev.system) / totald) * 100.0;

   
    cout << "CPU calc: prevTotal=" << prevTotal << ", currTotal=" << currTotal
         << ", totald=" << totald << ", idled=" << idled << endl;

    return ((totald - idled) / totald) * 100.0;
}

void printCpuUsage() {
    CpuStats stat1 = getCpuStats();
    sleep(2); // Ölçüm aralığını 2 saniyeye çıkardık 1 cpu değerini 0 dışında aşabildiğimiz bir saniye değildi
    CpuStats stat2 = getCpuStats();

    double userPerc = 0.0, systemPerc = 0.0, idlePerc = 0.0;
    double usage = calculateCpuUsage(stat1, stat2, userPerc, systemPerc, idlePerc);

    cout << fixed;
    cout.precision(2);
    cout << "Toplam CPU Kullanımı: %" << usage << endl;
    cout << "  Kullanıcı (User): %" << userPerc
         << ", Sistem (System): %" << systemPerc
         << ", Boşta (Idle): %" << idlePerc << endl;
}

void collect_system_info(SystemInfo& info) {
    // CPU Info
    CpuStats stat1 = getCpuStats();
    sleep(2); 
    CpuStats stat2 = getCpuStats();
    info.cpu = stat2;
    calculateCpuUsage(stat1, stat2, info.userPerc, info.systemPerc, info.idlePerc);

    // Memory Info
    ifstream meminfo("/proc/meminfo");
    string line;
    long memFree = 0, buffers = 0, cached = 0, swapFree = 0;
    while (getline(meminfo, line)) {
        istringstream iss(line);
        string key;
        long value;
        string unit;
        iss >> key >> value >> unit;

        if (key == "MemTotal:") info.memTotal = value;
        else if (key == "MemFree:") memFree = value;
        else if (key == "Buffers:") buffers = value;
        else if (key == "Cached:") cached = value;
        else if (key == "SwapTotal:") info.swapTotal = value;
        else if (key == "SwapFree:") swapFree = value;
    }
    info.memUsed = info.memTotal - memFree - buffers - cached;
    info.swapUsed = info.swapTotal - swapFree;

    // Process Info
    info.processes = getTopProcesses(100);

    // Disk Info
    info.disks.clear();
    ifstream diskstats("/proc/diskstats");
    while (getline(diskstats, line)) {
        istringstream iss(line);
        unsigned int major, minor;
        string dev_name;
        unsigned long reads_completed, reads_merged, sectors_read, read_time,
                      writes_completed, writes_merged, sectors_written, write_time;
        iss >> major >> minor >> dev_name >> reads_completed >> reads_merged >> sectors_read >> read_time
            >> writes_completed >> writes_merged >> sectors_written >> write_time;

        if (major == 8 || major == 259) {
            DiskInfo disk;
            disk.name = dev_name;
            disk.io_read = sectors_read * 512;
            disk.io_write = sectors_written * 512;

            string path = "/dev/" + dev_name;
            struct statvfs stat;
            if (statvfs(path.c_str(), &stat) == 0) {
                disk.total_space = stat.f_blocks * stat.f_frsize / 1024;
                disk.used_space = (stat.f_blocks - stat.f_bfree) * stat.f_frsize / 1024;
            } else {
                disk.total_space = 0;
                disk.used_space = 0;
            }
            info.disks.push_back(disk);
        }
    }

    // Network Info
    info.networks.clear();
    ifstream netdev("/proc/net/dev");
    getline(netdev, line);
    getline(netdev, line);
    while (getline(netdev, line)) {
        istringstream iss(line);
        string iface;
        unsigned long rx_bytes, rx_packets, rx_errs, rx_drop, tx_bytes, tx_packets, tx_errs, tx_drop;
        iss >> iface >> rx_bytes >> rx_packets >> rx_errs >> rx_drop >> tx_bytes >> tx_packets >> tx_errs >> tx_drop;
        iface.pop_back();

        NetworkInfo net;
        net.interface = iface;
        net.bytes_received = rx_bytes;
        net.bytes_sent = tx_bytes;
        net.active_connections = 0;
        info.networks.push_back(net);
    }

    ifstream tcp("/proc/net/tcp");
    int conn_count = 0;
    while (getline(tcp, line)) {
        if (line.find("ESTABLISHED") != string::npos) {
            conn_count++;
        }
    }
    for (auto& net : info.networks) {
        net.active_connections = conn_count;
    }
}

void printMemoryUsage() {
    ifstream meminfo("/proc/meminfo");
    string line;
    long memTotal = 0, memFree = 0, buffers = 0, cached = 0, swapTotal = 0, swapFree = 0;

    while (getline(meminfo, line)) {
        istringstream iss(line);
        string key;
        long value;
        string unit;
        iss >> key >> value >> unit;

        if (key == "MemTotal:") memTotal = value;
        else if (key == "MemFree:") memFree = value;
        else if (key == "Buffers:") buffers = value;
        else if (key == "Cached:") cached = value;
        else if (key == "SwapTotal:") swapTotal = value;
        else if (key == "SwapFree:") swapFree = value;
    }

    long memUsed = memTotal - memFree - buffers - cached;
    double memTotalGB = memTotal / 1024.0 / 1024.0;
    double memUsedGB = memUsed / 1024.0 / 1024.0;
    double swapUsed = (swapTotal - swapFree) / 1024.0 / 1024.0;
    double swapTotalGB = swapTotal / 1024.0 / 1024.0;

    cout << "Total RAM: " << memTotalGB << " GB\n"
         << "Used: " << memUsedGB << " GB\n"
         << "Swap: " << swapUsed << " GB / " << swapTotalGB << " GB\n";
}

vector<ProcessInfo> getTopProcesses(int n) {
    vector<ProcessInfo> processes;
    DIR* dir = opendir("/proc");

    if (!dir) return processes;

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        if (!isdigit(*entry->d_name)) continue;

        int pid = stoi(entry->d_name);
        string statPath = "/proc/" + string(entry->d_name) + "/stat";
        ifstream statFile(statPath);
        if (!statFile.is_open()) continue;

        string comm;
        char dummy;
        long utime, stime;
        int i = 1;
        string value;
        vector<string> tokens;

        while (statFile >> value) tokens.push_back(value);
        if (tokens.size() > 13) {
            utime = stol(tokens[13]);
            stime = stol(tokens[14]);
            comm = tokens[1];
            comm = comm.substr(1, comm.length() - 2);
            long long totalTime = utime + stime;
            processes.push_back({pid, comm, 0.0, totalTime});
        }
        statFile.close();
    }
    closedir(dir);

    sleep(2);

    vector<ProcessInfo> updated_processes;
    dir = opendir("/proc");
    if (!dir) return processes;

    while ((entry = readdir(dir)) != nullptr) {
        if (!isdigit(*entry->d_name)) continue;

        int pid = stoi(entry->d_name);
        string statPath = "/proc/" + string(entry->d_name) + "/stat";
        ifstream statFile(statPath);
        if (!statFile.is_open()) continue;

        string comm;
        long utime, stime;
        string value;
        vector<string> tokens;

        while (statFile >> value) tokens.push_back(value);
        if (tokens.size() > 13) {
            utime = stol(tokens[13]);
            stime = stol(tokens[14]);
            comm = tokens[1];
            comm = comm.substr(1, comm.length() - 2);
            long long currTime = utime + stime;

            for (const auto& proc : processes) {
                if (proc.pid == pid) {
                    double deltaTicks = currTime - proc.prevCpuTime;
                    double cpuUsage = (deltaTicks / sysconf(_SC_CLK_TCK)) * 100.0;
                    updated_processes.push_back({pid, comm, cpuUsage, currTime});
                    break;
                }
            }
        }
        statFile.close();
    }
    closedir(dir);

    sort(updated_processes.begin(), updated_processes.end(),
        [](const ProcessInfo& a, const ProcessInfo& b) {
            return a.cpuUsage > b.cpuUsage;
        });

    if (updated_processes.size() > (size_t)n)
        updated_processes.resize(n);

    return updated_processes;
}

void printTopProcesses(int n) {
    cout << fixed;
    cout.precision(2);
    cout << "En çok CPU kullanan " << n << " süreç:\n";
    vector<ProcessInfo> top = getTopProcesses(n);
    int i = 1;
    for (const auto& p : top) {
        cout << i++ << ". " << p.name << " (PID: " << p.pid << ") - %" << p.cpuUsage << endl;
    }
}

void printDiskUsage() {
    SystemInfo info;
    collect_system_info(info);
    cout << fixed;
    cout.precision(2);
    cout << "Disk Usage:\n";
    for (const auto& disk : info.disks) {
        cout << "  " << disk.name << ":\n"
             << "    Total: " << disk.total_space / 1024.0 / 1024.0 << " GB\n"
             << "    Used: " << disk.used_space / 1024.0 / 1024.0 << " GB\n"
             << "    IO Read: " << disk.io_read / 1024.0 / 1024.0 << " MB\n"
             << "    IO Write: " << disk.io_write / 1024.0 / 1024.0 << " MB\n";
    }
}

void printNetworkUsage() {
    SystemInfo info;
    collect_system_info(info);
    cout << fixed;
    cout.precision(2);
    cout << "Network Usage:\n";
    for (const auto& net : info.networks) {
        cout << "  " << net.interface << ":\n"
             << "    Sent: " << net.bytes_sent / 1024.0 / 1024.0 << " MB\n"
             << "    Received: " << net.bytes_received / 1024.0 / 1024.0 << " MB\n"
             << "    Active Connections: " << net.active_connections << "\n";
    }
}