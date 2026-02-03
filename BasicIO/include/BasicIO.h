#ifndef BASICIO_H
#define BASICIO_H
#include <cstdint>
#include <fstream>
#include <vector>

namespace BasicIO {
    uint8_t read_byte(std::fstream &ifs);
    uint16_t read_word(std::fstream &ifs);
    uint32_t read_dword(std::fstream &ifs);
    std::string read_32bit_string(std::fstream &ifs);
    uint64_t read_qword(std::fstream &ifs);
    std::istream &read_buffer(std::fstream &ifs, char *buffer, uint32_t count);
    void write_byte(std::fstream &ofs, uint8_t data);
    void write_word(std::fstream &ofs, uint16_t data);
    void write_dword(std::fstream &ofs, uint32_t data);
    void write_32bit_string(std::fstream &ofs, const std::string &data);
    void write_qword(std::fstream &ofs, uint64_t data);
    void write_buffer(std::fstream &ofs, const char *buffer, uint32_t count);

    std::vector<char> read_file(const std::string &path);
    void write_file(const std::string &path, const std::vector<char>& data);
    std::vector<int32_t> read_file_i32(const std::string &path);
}

#endif //BASICIO_H
