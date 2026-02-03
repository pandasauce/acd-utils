#include "BasicIO.h"
#include <cassert>

namespace BasicIO {
    uint8_t read_byte(std::fstream &ifs) {
        uint8_t value;
        ifs.read(reinterpret_cast<char *>(&value), sizeof(uint8_t));
        return value;
    }

    uint16_t read_word(std::fstream &ifs) {
        uint16_t value;
        ifs.read(reinterpret_cast<char *>(&value), sizeof(uint16_t));
        return value;
    }

    uint32_t read_dword(std::fstream &ifs) {
        uint32_t value;
        ifs.read(reinterpret_cast<char *>(&value), sizeof(uint32_t));
        return value;
    }

    std::string read_32bit_string(std::fstream &ifs) {
        uint32_t str_sz = read_dword(ifs);
        if (str_sz > 0) {
            std::vector<char> str_bytes;
            str_bytes.resize(str_sz);
            read_buffer(ifs, str_bytes.data(), str_sz);

            assert(str_bytes.size() == str_sz);
            return {str_bytes.begin(), str_bytes.end()};
        }
        return {};
    }

    uint64_t read_qword(std::fstream &ifs) {
        uint64_t value;
        ifs.read(reinterpret_cast<char *>(&value), sizeof(uint64_t));
        return value;
    }

    std::istream &read_buffer(std::fstream &ifs, char *buffer, const uint32_t count) { return ifs.read(buffer, count); }

    void write_byte(std::fstream &ofs, uint8_t data) { ofs.write(reinterpret_cast<char *>(&data), 1); }

    void write_word(std::fstream &ofs, uint16_t data) { ofs.write(reinterpret_cast<char *>(&data), sizeof(uint16_t)); }

    void write_dword(std::fstream &ofs, uint32_t data) { ofs.write(reinterpret_cast<char *>(&data), sizeof(uint32_t)); }

    void write_32bit_string(std::fstream &ofs, const std::string &data) {
        write_dword(ofs, data.length());
        if (!data.empty()) {
            write_buffer(ofs, data.data(), data.length());
        }
    }

    void write_qword(std::fstream &ofs, uint64_t data) { ofs.write(reinterpret_cast<char *>(&data), sizeof(uint64_t)); }

    void write_buffer(std::fstream &ofs, const char *buffer, const uint32_t count) { ofs.write(buffer, count); }


    std::vector<char> read_file(const std::string &path) {
        auto ifs = std::ifstream(path, std::ios_base::in | std::ios_base::binary);
        auto pos = ifs.tellg();
        ifs.seekg(0, std::ios_base::end);
        auto end_pos = ifs.tellg();
        ifs.seekg(pos);
        std::vector<char> data;
        data.resize(end_pos);
        ifs.read(data.data(), end_pos);
        return data;
    }

    void write_file(const std::string &path, const std::vector<char> &data) {
        auto ofs = std::fstream(path, std::ios_base::out | std::ios_base::binary);
        ofs.write(data.data(), data.size());
        ofs.flush();
        ofs.close();
    }

    std::vector<int32_t> read_file_i32(const std::string &path) {
        auto ifs = std::ifstream(path, std::ios_base::in | std::ios_base::binary);
        auto pos = ifs.tellg();
        ifs.seekg(0, std::ios_base::end);
        auto end_pos = ifs.tellg();
        auto count = end_pos / sizeof(int32_t);
        ifs.seekg(pos);
        std::vector<int32_t> data;
        data.resize(count);
        ifs.read(reinterpret_cast<char *>(data.data()), end_pos);
        return data;
    }
} // namespace BasicIO
