#include <algorithm>
#include <cstring>
#include <mutex>
#include <chrono>
#include "memory_report.h"
memory_report::memory_report(int id, size_t size, const char* owner, const char* description, std::mutex* stream_mtx)
	: m_id(id), m_size(size), m_status(true), m_memory_address(nullptr), m_stream_mtx(stream_mtx)
{
	{
		std::lock_guard<std::mutex> lock(*m_stream_mtx);
		std::cout << "memory_report [ID: " << m_id << "], has been created." << std::endl;
	}
	size_t ownerLen = strlen(owner) + 1;
	m_owner = new char[ownerLen];
	strcpy_s(m_owner, ownerLen, owner);

	size_t descLen = strlen(description) + 1;
	m_description = new char[descLen];
	strcpy_s(m_description, descLen, description);
}
memory_report::memory_report(const memory_report& other)
	: m_id(other.m_id), m_memory_address(other.m_memory_address), m_size(other.m_size), m_time_stamp(other.m_time_stamp), m_status(other.m_status), m_stream_mtx(other.m_stream_mtx)
{
	{
		std::lock_guard<std::mutex> lock(*m_stream_mtx);
		std::cout << "memory_report id [" << m_id << "], is shutting down." << std::endl;
	}
	size_t ownerLen = strlen(other.m_owner) + 1;
	m_owner = new char[ownerLen];
	strcpy_s(m_owner, ownerLen, other.m_owner);

	size_t descLen = strlen(other.m_description) + 1;
	m_description = new char[descLen];
	strcpy_s(m_description, descLen, other.m_description);
}
memory_report& memory_report::operator=(const memory_report& other) 
{
	if (this != &other)
	{
		delete[] m_owner;
		delete[] m_description;
		m_memory_address = nullptr;
		m_owner = nullptr;
		m_description = nullptr;

		m_id = other.m_id;
		m_memory_address = other.m_memory_address;
		m_size = other.m_size;
		size_t ownerLen = strlen(other.m_owner) + 1;
		m_owner = new char[ownerLen];
		strcpy_s(m_owner, ownerLen, other.m_owner);

		size_t descLen = strlen(other.m_description) + 1;
		m_description = new char[descLen];
		strcpy_s(m_description, descLen, other.m_description);
		m_time_stamp = other.m_time_stamp;
		m_status = other.m_status;
		m_stream_mtx = other.m_stream_mtx;
	}
	return *this;
}
memory_report::memory_report(memory_report&& other) noexcept
	: m_id(other.m_id), m_memory_address(other.m_memory_address), m_size(other.m_size), m_owner(other.m_owner), m_description(other.m_description), m_time_stamp(other.m_time_stamp), m_status(other.m_status), m_stream_mtx(other.m_stream_mtx)
{
	other.m_memory_address = nullptr;
	other.m_owner = nullptr;
	other.m_description = nullptr;
}
memory_report& memory_report::operator=(memory_report&& other) noexcept
{
	if (this != &other)
	{
		delete[] m_owner;
		delete[] m_description;
		m_memory_address = nullptr;
		m_owner = nullptr;
		m_description = nullptr;

		m_id = other.m_id;
		m_memory_address = other.m_memory_address;
		m_size = other.m_size;
		m_owner = other.m_owner;
		m_description = other.m_description;
		m_time_stamp = other.m_time_stamp;
		m_status = other.m_status;
		m_stream_mtx = other.m_stream_mtx;

		other.m_memory_address = nullptr;
		other.m_owner = nullptr;
		other.m_description = nullptr;
	}
	return *this;
}
memory_report::~memory_report()
{
	delete[] m_owner;
	delete[] m_description;
	m_memory_address = nullptr;
	m_owner = nullptr;
	m_description = nullptr;
}
void memory_report::set_memory_address(void* memory_address)
{
	m_memory_address = memory_address;
}
void* memory_report::get_memory_address()
{
	return m_memory_address;
}
void memory_report::set_time_stamp(std::chrono::system_clock::time_point time_stamp)
{
	m_time_stamp = time_stamp;
}
size_t memory_report::get_size()
{
	return m_size;
}
void memory_report::log_memory_report()
{
	std::time_t tt = std::chrono::system_clock::to_time_t(m_time_stamp);
	struct tm localTime;         
	localtime_s(&localTime, &tt); 
	char timeBuffer[16];
	std::strftime(timeBuffer, sizeof(timeBuffer), "%H:%M:%S", &localTime);
	auto duration = m_time_stamp.time_since_epoch();
	auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count();
	long long subSeconds = nanoseconds % 1000000000;
	{
		std::lock_guard<std::mutex> lock(*m_stream_mtx);
		std::cout << "\n========================================\n"
			<< " SYSTEM MEMORY AUDIT [ID: " << m_id << "]\n"
			<< "----------------------------------------\n"
			<< "Address:\t" << m_memory_address << "\n"
			<< "Size:\t\t" << m_size << " bytes\n"
			<< "Owner:\t\t" << (m_owner ? m_owner : "NULL") << "\n"
			<< "Description:\t" << (m_description ? m_description : "N/A") << "\n"
			<< "Timestamp:\t" << timeBuffer << "." << subSeconds << "ns\n"
			<< "Status:\t\t[" << (m_status ? "HEALTHY" : "CORRUPT") << "]\n"
			<< "========================================\n" << std::endl;
	}
}