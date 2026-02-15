#ifndef ANALYZER_H
#define ANALYZER_H
#include "collector.h"

void sort_processes_by_cpu(std::vector<ProcessInfo>& processes);
std::vector<ProcessInfo> filter_processes_by_name(const std::vector<ProcessInfo>& processes, const std::string& name);

#endif
