#ifndef CLI_H
#define CLI_H
#include "../core/collector.h"

void init_cli();
void display_help();
void display_cpu_info(const SystemInfo& info);
void display_mem_info(const SystemInfo& info);
void display_disk_info(const SystemInfo& info);
void display_network_info(const SystemInfo& info);
void display_top_n_processes(const std::vector<ProcessInfo>& processes, int n);


#endif