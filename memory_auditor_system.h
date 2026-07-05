#pragma once
#include <vector>
#include <mutex>
#include "memory_report.h"
class memory_auditor_system
{
public:
	memory_auditor_system(int memory_pool_size, std::mutex* stream_mtx);
	~memory_auditor_system();
	void* add_report(memory_report&& memory_report);
	void remove_report(void* memory_address);
	void log_memory_reports();
private:
	void* allocate_memory(size_t size);
	void refractor_memory_pool();
	size_t m_memory_pool_size;
	std::mutex* m_stream_mtx;
	size_t m_unavailable_memory;
	std::vector<memory_report> m_memory_reports;
	unsigned char* m_memory_pool;
};