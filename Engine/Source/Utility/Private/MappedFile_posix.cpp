#include "../Public/MappedFile.hpp"


#if !defined(_WIN32)

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

// i did not test this yet

bool MappedFile::open(const std::string &path, Mode mode, size_t write_size)
{
    close();

    const bool read_only = (mode == Mode::Read);

    int fd = ::open(path.c_str(),
        read_only ? O_RDONLY : (O_RDWR | O_CREAT | O_TRUNC),
        0644);
    if (fd < 0)
        return false;

    size_t size = 0;
    if (read_only)
    {
        struct stat st;
        if (fstat(fd, &st) != 0)
        {
            ::close(fd);
            return false;
        }
        size = static_cast<size_t>(st.st_size);
    } else
    {
        if (ftruncate(fd, static_cast<off_t>(write_size)) != 0)
        {
            ::close(fd);
            return false;
        }
        size = write_size;
    }

    void *data = nullptr;
    if (size > 0) // mmap fails with length 0
    {
        data = mmap(nullptr, size,
            read_only ? PROT_READ : (PROT_READ | PROT_WRITE),
            read_only ? MAP_PRIVATE : MAP_SHARED,
            fd, 0);
        if (data == MAP_FAILED)
        {
            ::close(fd);
            return false;
        }
    }

    m_native_file = fd;
    m_mapped_data = data;
    m_mapped_size = size;
    m_is_open = true;
    return true;
}

void MappedFile::close()
{
    if (!m_is_open)
        return;

    if (m_mapped_data)
        munmap(m_mapped_data, m_mapped_size);
    ::close(static_cast<int>(m_native_file));

    m_mapped_data = nullptr;
    m_mapped_size = 0;
    m_native_file = -1;
    m_is_open = false;
}


#endif