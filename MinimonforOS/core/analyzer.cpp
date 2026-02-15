#include "analyzer.h"
#include <algorithm>

void sort_processes_by_cpu(std::vector<ProcessInfo>& processes) {
    std::sort(processes.begin(), processes.end(),
              [](const ProcessInfo& a, const ProcessInfo& b) {
                  return a.cpuUsage > b.cpuUsage;
              });
}

std::vector<ProcessInfo> filter_processes_by_name(const std::vector<ProcessInfo>& processes, const std::string& name) {
    std::vector<ProcessInfo> filtered;
    for (const auto& proc : processes) {
        if (proc.name.find(name) != std::string::npos) {
            filtered.push_back(proc);
        }
    }
    return filtered;
}
