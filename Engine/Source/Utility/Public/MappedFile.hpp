#pragma once 

#include <string>
#include <cstddef>
#include <cstdint>
#include <utility>


// not sure what i was expcting to use this for at this stage :))

class MappedFile
{
public:
    enum class Mode
    {
        Read,   // open an existing file, map it read-only
        Write   // create/truncate a file of a given size, map it read/write
    };

    MappedFile() = default;
    ~MappedFile() { close(); }

    MappedFile(const MappedFile &)            = delete;
    MappedFile &operator=(const MappedFile &) = delete;

    MappedFile(MappedFile &&other) noexcept { swap(other); }
    MappedFile &operator=(MappedFile &&other) noexcept
    {
        if (this != &other)
        {
            close();
            swap(other);
        }
        return *this;
    }

    bool open(const std::string &path, Mode mode, size_t write_size = 0);
    bool open_read(const std::string &path) { return open(path, Mode::Read); }
    bool open_write(const std::string &path, size_t size) { return open(path, Mode::Write, size); }
    void close();

    const void *get_data() const { return m_mapped_data; }
    void       *get_data()       { return m_mapped_data; }
    size_t      get_size() const { return m_mapped_size; }
    bool        is_open()  const { return m_is_open; }

private:
    void swap(MappedFile &o) noexcept
    {
        std::swap(m_is_open, o.m_is_open);
        std::swap(m_mapped_data, o.m_mapped_data);
        std::swap(m_mapped_size, o.m_mapped_size);
        std::swap(m_native_file, o.m_native_file);
        std::swap(m_native_mapping, o.m_native_mapping);
    }

    bool   m_is_open     = false;
    void  *m_mapped_data = nullptr;
    size_t m_mapped_size = 0;

    // Platform-defined meaning:
    //   Windows: file HANDLE and file-mapping HANDLE
    //   POSIX:   file descriptor (native_mapping unused)
    intptr_t m_native_file    = -1;
    intptr_t m_native_mapping = 0;
};