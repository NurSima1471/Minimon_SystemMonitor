#ifndef COLLECTOR_H
#define COLLECTOR_H

#include <string>
#include <vector>

struct CpuStats {
    long long user, nice, system, idle, iowait, irq, softirq, steal;
};

struct ProcessInfo {
    int pid;
    std::string name;
    double cpuUsage;
    long long prevCpuTime;
};

struct DiskInfo {
    std::string name;
    unsigned long total_space; // KB
    unsigned long used_space;  // KB
    unsigned long io_read;     // Bytes
    unsigned long io_write;    // Bytes
};

struct NetworkInfo {
    std::string interface;
    unsigned long bytes_sent;
    unsigned long bytes_received;
    int active_connections;
};

struct SystemInfo {
    CpuStats cpu;
    double userPerc;
    double systemPerc;
    double idlePerc;
    long memTotal;      
    long memUsed;       
    long swapTotal;     
    long swapUsed;      
    std::vector<ProcessInfo> processes;
    std::vector<DiskInfo> disks;
    std::vector<NetworkInfo> networks;
};

void collect_system_info(SystemInfo& info);
double calculateCpuUsage(const CpuStats& prev, const CpuStats& curr, double& userPerc, double& systemPerc, double& idlePerc);
std::vector<ProcessInfo> getTopProcesses(int n);
void printCpuUsage();
void printMemoryUsage();
void printTopProcesses(int n);
void printDiskUsage();
void printNetworkUsage();

#endif