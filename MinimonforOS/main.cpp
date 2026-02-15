#include <iostream>
#include <string>
#include "core/collector.h"
#include "core/analyzer.h"
#include "core/reporter.h"
#include "ui/cli.h"
#include "utils/config.h"

int main(int argc, char* argv[]) {
    // Initialize configuration
    init_config();

    
    std::cout << "MiniMon Sistem İzleyici'ye Hoş Geldiniz!\n";
    std::cout << "Kullanılabilir komutlar:\n";
    std::cout << "  cpu      - CPU kullanım bilgilerini gösterir\n";
    std::cout << "  mem      - Bellek (RAM ve swap) kullanımını gösterir\n";
    std::cout << "  disk     - Disk kullanım bilgilerini gösterir\n";
    std::cout << "  net      - Ağ (network) kullanımını gösterir\n";
    std::cout << "  top [n]  - En çok CPU kullanan ilk n süreci listeler (varsayılan: 5)\n";
    std::cout << "  report   - Sistem bilgilerini CSV formatında dışa aktarır\n";
    std::cout << "\nLütfen bir komut girin.\n\n";

    if (argc < 2) {
        display_help();
        return 1;
    }

    // Collect system information
    SystemInfo sys_info;
    collect_system_info(sys_info);

    std::string command = argv[1];
    if (command == "cpu") {
        display_cpu_info(sys_info);
    } else if (command == "mem") {
        display_mem_info(sys_info);
    } else if (command == "disk") {
        display_disk_info(sys_info);
    } else if (command == "net") {
        display_network_info(sys_info);
    } else if (command == "top") {
        int n = (argc == 3) ? std::stoi(argv[2]) : 5;
        display_top_n_processes(sys_info.processes, n);
    } else if (command == "report") {
        generate_report(sys_info, "report.csv");
        std::cout << "Report generated: report.csv\n";
    } else {
        display_help();
        return 1;
    }

    return 0;
} 