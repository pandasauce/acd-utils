#include "AcdReader.h"
#include <BasicIO.h>

namespace AcdUtils {
    using namespace BasicIO;

    std::vector<encrypted_entry_t> AcdUtils::AcdReader::get_encrypted_entries() {
        // some fuckery from CM
        if (read_dword(ifs) == -1111) {
            read_dword(ifs);
        } else {
            ifs.seekg(0);
        }

        std::vector<encrypted_entry_t> encrypted_entries;
        while (ifs.tellg() < acd_sz) {
            std::string name = read_32bit_string(ifs);
            const std::vector<int32_t> encrypted_buffer = read_encrypted_buffer();
            encrypted_entries.emplace_back(name, encrypted_buffer);
        }

        return encrypted_entries;
    }

    std::vector<int32_t> AcdUtils::AcdReader::read_encrypted_buffer() {
        std::vector<int32_t> encrypted_data;
        uint32_t data_sz = read_dword(ifs);
        encrypted_data.reserve(data_sz * sizeof(int32_t));
        for (int i = 0; i < data_sz; i++) {
            encrypted_data.push_back(static_cast<int32_t>(read_dword(ifs)));
        }

        return encrypted_data;
    }
} // namespace AcdUtils
