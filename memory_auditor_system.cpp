#include <algorithm>
#include <vector>
#include "memory_auditor_system.h"
#include "memory_report.h"

memory_auditor_system::memory_auditor_system(int memory_pool_size, std::mutex* stream_mtx) : m_memory_pool_size(memory_pool_size), m_stream_mtx(stream_mtx)
{
	{
		std::lock_guard<std::mutex> lock(*m_stream_mtx);
		std::cout << "memory_auditor_system is starting up." << std::endl;
		std::cout << "memory_auditor_system has " << memory_pool_size << " bytes memory." << std::endl;
	}
	m_memory_pool = new unsigned char[m_memory_pool_size];
	m_unavailable_memory = 0;
}
memory_auditor_system::~memory_auditor_system()
{
	{
		std::lock_guard<std::mutex> lock(*m_stream_mtx);
		std::cout << "memory_auditor_system is shutting down." << std::endl;
	}
	m_memory_reports.clear();
	delete[] m_memory_pool;
	m_memory_pool = nullptr;
}
void* memory_auditor_system::add_report(memory_report&& memory_report)
{
	{
		std::lock_guard<std::mutex> lock(*m_stream_mtx);
		std::cout << "adding report to memory auditor system." << std::endl;
	}
	memory_report.set_time_stamp(std::chrono::system_clock::now());
	void* memory_address = allocate_memory(memory_report.get_size());
	memory_report.set_memory_address(memory_address);
	m_memory_reports.push_back(memory_report);
	return memory_address;
}
void memory_auditor_system::remove_report(void* memory_address)
{
	std::erase_if(m_memory_reports, [memory_address](memory_report& memory_report){
		return memory_report.get_memory_address() == memory_address;
		});
	refractor_memory_pool();
}
void* memory_auditor_system::allocate_memory(size_t size)
{
	if (m_memory_pool_size < m_unavailable_memory + size)
	{
		return nullptr;
	}
	void* memory_address = static_cast<void*>(m_memory_pool + m_unavailable_memory);
	m_unavailable_memory += size;
	return memory_address;
}

void memory_auditor_system::refractor_memory_pool()
{
	size_t unavailable_memory = 0;
	std::for_each(m_memory_reports.begin(), m_memory_reports.end(), [&](memory_report& memory_report) {
			if (memory_report.get_memory_address() != unavailable_memory + m_memory_pool)
			{
				memory_report.set_memory_address(unavailable_memory + m_memory_pool);
			}
			unavailable_memory += memory_report.get_size();
		});
	m_unavailable_memory = unavailable_memory;
}

void memory_auditor_system::log_memory_reports()
{
	std::for_each(m_memory_reports.begin(), m_memory_reports.end(), [](memory_report& memory_report) {
		memory_report.log_memory_report();
		});
}