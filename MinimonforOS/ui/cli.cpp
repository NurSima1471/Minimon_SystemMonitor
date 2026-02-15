#include "cli.h"
#include <iostream>
#include <ncurses.h>
#include <iomanip>

void init_cli() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    start_color();
    init_pair(1, COLOR_CYAN, COLOR_BLACK);
}

void display_help() {
    std::cout << "Usage: MinimonforOS <command> [args]\n";
    std::cout << "Commands:\n";
    std::cout << "  cpu          Display CPU usage\n";
    std::cout << "  mem          Display memory usage\n";
    std::cout << "  disk         Display disk usage\n";
    std::cout << "  net          Display network usage\n";
    std::cout << "  top [N]      Display top N processes by CPU usage\n";
    std::cout << "  report       Generate system report\n";
}

void display_cpu_info(const SystemInfo& info) {
    init_cli();
    attron(COLOR_PAIR(1));
    printw("CPU Usage: %.2f%%\n", info.userPerc + info.systemPerc);
    printw("  User: %.2f%%, System: %.2f%%, Idle: %.2f%%\n",
           info.userPerc, info.systemPerc, info.idlePerc);
    printw("\nPress any key to exit...");
    attroff(COLOR_PAIR(1));
    refresh();
    getch();
    endwin();
}

void display_mem_info(const SystemInfo& info) {
    init_cli();
    attron(COLOR_PAIR(1));
    printw("Total RAM: %.2f GB\n", info.memTotal / 1024.0 / 1024.0);
    printw("Used: %.2f GB\n", info.memUsed / 1024.0 / 1024.0);
    printw("Swap: %.2f GB / %.2f GB\n",
           info.swapUsed / 1024.0 / 1024.0, info.swapTotal / 1024.0 / 1024.0);
    printw("\nPress any key to exit...");
           attroff(COLOR_PAIR(1));
    refresh();
    getch();
    endwin();
}

void display_disk_info(const SystemInfo& info) {
    init_cli();
    attron(COLOR_PAIR(1));
    printw("Disk Usage:\n");
    for (const auto& disk : info.disks) {
        printw("  %s:\n", disk.name.c_str());
        printw("    Total: %.2f GB\n", disk.total_space / 1024.0 / 1024.0);
        printw("    Used: %.2f GB\n", disk.used_space / 1024.0 / 1024.0);
        printw("    IO Read: %.2f MB\n", disk.io_read / 1024.0 / 1024.0);
        printw("    IO Write: %.2f MB\n", disk.io_write / 1024.0 / 1024.0);
    }
     printw("\nPress any key to exit...");
    attroff(COLOR_PAIR(1));
    refresh();
    getch();
    endwin();
}

void display_network_info(const SystemInfo& info) {
    init_cli();
    attron(COLOR_PAIR(1));
    printw("Network Usage:\n");
    for (const auto& net : info.networks) {
        printw("  %s:\n", net.interface.c_str());
        printw("    Sent: %.2f MB\n", net.bytes_sent / 1024.0 / 1024.0);
        printw("    Received: %.2f MB\n", net.bytes_received / 1024.0 / 1024.0);
        printw("    Active Connections: %d\n", net.active_connections);
    }
     printw("\nPress any key to exit...");
    attroff(COLOR_PAIR(1));
    refresh();
    getch();
    endwin();
}

void display_top_n_processes(const std::vector<ProcessInfo>& processes, int n) {
    init_cli();
    attron(COLOR_PAIR(1));
    printw("Top %d CPU-consuming processes:\n", n);
    int i = 1;
    for (const auto& proc : processes) {
        if (i > n) break;
        printw("%d. %s (PID: %d) - %.2f%%\n", i++, proc.name.c_str(), proc.pid, proc.cpuUsage);
    }
     printw("\nPress any key to exit...");
    attroff(COLOR_PAIR(1));
    refresh();
    getch();
    endwin();
}