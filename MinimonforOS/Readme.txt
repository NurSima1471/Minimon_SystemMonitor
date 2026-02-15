MiniMonforOS: System Resource Monitoring Tool
Overview
MiniMonforOS is a command-line tool developed for the SWE-208 Operating System Term Project. It monitors system resources (CPU, RAM, Disk, Network, and Processes) on Linux systems and generates CSV reports. The tool is implemented in C++ using ncurses for a user-friendly CLI interface.
Features

CPU Utilization: Displays total CPU usage, user, system, and idle percentages using /proc/stat.
Memory Utilization: Shows total RAM, used RAM, and swap usage from /proc/meminfo.
Disk Utilization: Lists connected disks, their capacity, used/free space, and I/O statistics using /proc/diskstats and statvfs.
Network Activities: Monitors sent/received data per interface and active connection count from /proc/net/dev and /proc/net/tcp.
Process Information: Lists top processes by CPU usage with PID and name from /proc/[PID]/stat.
Reporting: Generates CSV reports with timestamped resource usage.
CLI Interface: Provides a color-coded interface using ncurses.

Requirements

Operating System: Linux (tested on Ubuntu)
Compiler: g++ (C++11 or later)
Libraries: ncurses (for CLI interface)
Tools: make (optional), stress (for testing CPU load)

Installation

Copy or download the MinimonforOS project folder to your system.

Navigate to the project directory:
cd MinimonforOS


Install required libraries:

sudo apt-get install libncurses5-dev libncursesw5-dev


Compile the project:

g++ main.cpp core/collector.cpp core/analyzer.cpp core/reporter.cpp ui/cli.cpp utils/config.cpp -o MinimonforOS -lncurses



Usage
Run the tool with the following commands:
./MinimonforOS <command>

Available commands:

cpu: Display CPU usage.
./MinimonforOS cpu

Example output:
CPU Usage: 43.52%
  User: 43.52%, System: 0.00%, Idle: 55.95%



mem: Display memory usage.
./MinimonforOS mem

Example output:
Total RAM: 7.62 GB
Used: 0.43 GB
Swap: 0.00 GB / 2.00 GB


disk: Display disk usage and I/O statistics.
./MinimonforOS disk


net: Display network activity.
./MinimonforOS net


top [N]: Display top N processes by CPU usage (default N=5).
./MinimonforOS top 5

Example output:
Top 5 CPU-consuming processes:
1. chrome (PID: 1234) - 14.30%
2. code (PID: 2345) - 10.10%
...


report: Generate a CSV report.

./MinimonforOS report

Output: report.csv


Project Structure
MinimonforOS/
├── main.cpp          # Entry point
├── core/
│   ├── collector.cpp # Resource monitoring
│   ├── collector.h
│   ├── analyzer.cpp  # Process sorting/filtering
│   ├── analyzer.h
│   ├── reporter.cpp  # CSV reporting
│   ├── reporter.h
├── ui/
│   ├── cli.cpp       # CLI interface
│   ├── cli.h
├── utils/
│   ├── config.cpp    # Configuration
│   ├── config.h
├── tests/
│   ├── test_collector.cpp # Unit tests
├── README.md         # User manual
├── TechnicalReport.pdf
├── report.csv        # Sample report


Testing CPU Load
To simulate CPU load for testing (e.g., to achieve ~43 % usage as in the project example):

Install stress:
sudo apt-get install stress


Run stress on all CPU cores (e.g., 16 cores):
stress --cpu 7 --timeout 30 &


Test CPU usage:
./MinimonforOS cpu



Troubleshooting

"No such file or directory": Ensure all .cpp and .h files are in the correct directories.
Low CPU usage: Use stress to generate load (see above).
ncurses errors: Verify libncurses5-dev is installed.

Authors

Nursima ÖRGEN B221202073
Alper YILMAZ B221202017

License
This project is submitted for SWE-208 Operating System Term Project.
