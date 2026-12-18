#include "../Public/MappedFile.hpp"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>


static std::wstring utf8ToWide(const std::string &s)
{
    if (s.empty()) return {};
    int len = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    std::wstring w(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &w[0], len);
    return w;
}

bool MappedFile::open(const std::string &path, Mode mode, size_t write_size)
{
    close();

    const bool read_only = (mode == Mode::Read);
    std::wstring path_w = utf8ToWide(path);

    HANDLE file = CreateFileW(path_w.c_str(),
        read_only ? GENERIC_READ : (GENERIC_READ | GENERIC_WRITE),
        read_only ? FILE_SHARE_READ : 0,
        nullptr,
        read_only ? OPEN_EXISTING : CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;

    unsigned long long size = 0;
    if (read_only)
    {
        LARGE_INTEGER li{};
        if (!GetFileSizeEx(file, &li))
        {
            CloseHandle(file);
            return false;
        }
        size = static_cast<unsigned long long>(li.QuadPart);
    } else
    {
        size = write_size;
    }


    // Windows can't map zero-length files 
    // treat them as open but empty.
    if (size == 0)
    {
        m_native_file = reinterpret_cast<intptr_t>(file);
        m_is_open = true;
        return true;
    }

    HANDLE mapping = CreateFileMappingW(file, nullptr,
        read_only ? PAGE_READONLY : PAGE_READWRITE,
        static_cast<DWORD>(size >> 32),
        static_cast<DWORD>(size & 0xFFFFFFFFull),
        nullptr);
    if (!mapping)
    {
        CloseHandle(file);
        return false;
    }

    void *data = MapViewOfFile(mapping,
        read_only ? FILE_MAP_READ : FILE_MAP_ALL_ACCESS, 0, 0, 0);
    if (!data)
    {
        CloseHandle(mapping);
        CloseHandle(file);
        return false;
    }

    m_native_file = reinterpret_cast<intptr_t>(file);
    m_native_mapping = reinterpret_cast<intptr_t>(mapping);
    m_mapped_data = data;
    m_mapped_size = static_cast<size_t>(size);
    m_is_open = true;
    return true;
}

void MappedFile::close()
{
    if (!m_is_open)
        return;

    if (m_mapped_data)
        UnmapViewOfFile(m_mapped_data);
    if (m_native_mapping)
        CloseHandle(reinterpret_cast<HANDLE>(m_native_mapping));
    CloseHandle(reinterpret_cast<HANDLE>(m_native_file));

    m_mapped_data = nullptr;
    m_mapped_size = 0;
    m_native_file = -1;
    m_native_mapping = 0;
    m_is_open = false;
}