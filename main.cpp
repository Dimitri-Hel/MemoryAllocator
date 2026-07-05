#include <iostream>
#include <vector>
#include <chrono>
#include <mutex>
#include <thread> // for sleep_for to see time differences
#include "memory_report.h"
#include "memory_auditor_system.h"

int main() {
    std::mutex stream_mtx;
    memory_auditor_system _memory_auditor_system(10000, &stream_mtx);
    {
        std::lock_guard<std::mutex> lock(stream_mtx);
        std::cout << "adding memory reports" << std::endl;
    }
    void* address1 = _memory_auditor_system.add_report(std::move(memory_report(1, 1000, "cpu", "assigning task", &stream_mtx)));
    void* address2 = _memory_auditor_system.add_report(std::move(memory_report(2, 200, "schedular", "filling in agenda", &stream_mtx)));
    void* address3 = _memory_auditor_system.add_report(std::move(memory_report(3, 2000, "node", "building application", &stream_mtx)));
    _memory_auditor_system.log_memory_reports();
    {
        std::lock_guard<std::mutex> lock(stream_mtx);
        std::cout << "removing memory reports" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    _memory_auditor_system.remove_report(address2);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    _memory_auditor_system.remove_report(address3);
    _memory_auditor_system.log_memory_reports();
    {
        std::lock_guard<std::mutex> lock(stream_mtx);
        std::cout << "adding new memory reports" << std::endl;
    }
    void* address4 = _memory_auditor_system.add_report(std::move(memory_report(4, 6000, "integer", "number storage", &stream_mtx)));
    _memory_auditor_system.log_memory_reports();
    return 0;
}