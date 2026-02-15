#include "core/collector.h"
#include <iostream>
#include <cassert>

void test_cpu_usage() {
    SystemInfo info;
    collect_system_info(info);
    assert(info.userPerc >= 0.0 && info.userPerc <= 100.0);
    assert(info.systemPerc >= 0.0 && info.systemPerc <= 100.0);
    assert(info.idlePerc >= 0.0 && info.idlePerc <= 100.0);
    std::cout << "CPU usage test passed.\n";
}

void test_memory_usage() {
    SystemInfo info;
    collect_system_info(info);
    assert(info.memTotal > 0);
    assert(info.memUsed >= 0);
    assert(info.swapTotal >= 0);
    std::cout << "Memory usage test passed.\n";
}

int main() {
    test_cpu_usage();
    test_memory_usage();
    std::cout << "All tests completed.\n";
    return 0;
}
