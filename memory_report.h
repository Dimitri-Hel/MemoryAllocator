#pragma once
#include <iostream>
#include <chrono>

class memory_report
{
public:
	memory_report(int id, size_t size, const char* owner, const char* description, std::mutex* stream_mtx);
	memory_report(const memory_report& other);
	memory_report& operator=(const memory_report& other);
	memory_report(memory_report&& other) noexcept;
	memory_report& operator=(memory_report&& other) noexcept;
	~memory_report();
	void set_memory_address(void* memory_address);
	void* get_memory_address();
	void set_time_stamp(std::chrono::system_clock::time_point time_stamp);
	size_t get_size();
	void log_memory_report();
protected:
	int m_id;
	void* m_memory_address;
	size_t m_size;
	std::mutex* m_stream_mtx;
	char* m_owner;
	char* m_description;
	std::chrono::system_clock::time_point m_time_stamp;
	bool m_status;
};