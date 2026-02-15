#include "reporter.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <iomanip>

void generate_report(const SystemInfo& info, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open report file: " << filename << std::endl;
        return;
    }

  
    std::time_t now = std::time(nullptr);
    char timestamp[32];
    std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", std::localtime(&now));

   
    file << "Timestamp,CPU_Usage,CPU_User,CPU_System,CPU_Idle,RAM_Used_MB,RAM_Total_MB,Swap_Used_MB,Swap_Total_MB\n";

  
    file << std::fixed << std::setprecision(2);
    file << timestamp << ","
         << (info.userPerc + info.systemPerc) << ","
         << info.userPerc << ","
         << info.systemPerc << ","
         << info.idlePerc << ","
         << info.memUsed / 1024.0 << ","
         << info.memTotal / 1024.0 << ","
         << info.swapUsed / 1024.0 << ","
         << info.swapTotal / 1024.0 << "\n";

  
    file << "\nProcesses\nPID,Name,CPU_Usage\n";
    for (const auto& proc : info.processes) {
        file << proc.pid << "," << proc.name << "," << proc.cpuUsage << "\n";
    }

    file.close();
}
