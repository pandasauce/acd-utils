#ifndef TAKEADUMP_ACDUTILS_INCLUDE_UTILS_H_
#define TAKEADUMP_ACDUTILS_INCLUDE_UTILS_H_
#include <map>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace AcdUtils {
    struct entry_t {
        std::string name;
        std::vector<char> data;
    };

    struct encrypted_entry_t {
        std::string name;
        std::vector<int32_t> data;
    };

    void unpack_acd(const std::string &acd_path, const std::string &data_path, const std::string &key);
    void pack_acd(const std::string &data_path, const std::string &acd_path, const std::string &key);

    std::string get_key(const std::string &car_name);
    std::vector<char> decrypt_acd_buffer(const std::vector<int32_t> &encrypted_buffer, const std::string &key);
    std::map<std::string, entry_t> decrypt_entries(const std::vector<encrypted_entry_t> &encrypted_entries,
                                                   const std::string &key);
    std::vector<int32_t> encrypt_acd_buffer(const std::vector<char> &plain_buffer, const std::string &key);
    std::vector<encrypted_entry_t> encrypt_entries(const std::vector<entry_t> &plain_entries, const std::string &key);
} // namespace AcdUtils

#endif // TAKEADUMP_ACDUTILS_INCLUDE_UTILS_H_
