#include <iostream>
#include <string>
#include <stdexcept>
#include <unistd.h>
#include <fcntl.h>

class FileWriter
{
    private:
        int fd;

    public:
        FileWriter(std::string filename)
        {
            fd = open(filename.c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0666);
            if (fd == -1)
                throw std::runtime_error("error opening file");
        }
        ~FileWriter() { close(fd); }
        void write(std::string data);
        FileWriter(const FileWriter &) = delete;
        FileWriter &operator=(const FileWriter &) = delete;
        FileWriter(FileWriter &&) = delete;
        FileWriter &operator=(const FileWriter &&) = delete;
};

void FileWriter::write(std::string data)
{
    ssize_t bytes_written;

    if ((bytes_written = ::write(fd, data.c_str(), data.size())) == -1)
        throw std::runtime_error("error writing file");

    if (static_cast<size_t>(bytes_written) != data.size())
        throw std::runtime_error("incomplete write");
}

int main()
{
    FileWriter foo("foo.txt");
    FileWriter bar("bar.txt");
    foo.write("This is good foo\n");
    bar.write("This is good bar\n");
}