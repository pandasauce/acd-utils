#include <AcdReader.h>
#include <BasicIO.h>
#include <filesystem>
#include <map>
#include <utils.h>
#include <vector>
#include <algorithm>

namespace AcdUtils {
    std::vector<char> decrypt_acd_buffer(const std::vector<int32_t> &encrypted_buffer, const std::string &key) {
        std::vector<char> decrypted_buffer;
        decrypted_buffer.reserve(encrypted_buffer.size());

        int j = 0;
        for (const int32_t i: encrypted_buffer) {
            int k = i - key[j];
            decrypted_buffer.push_back((char) (k < 0 ? (k + 256) : k));
            if (j == key.size() - 1) {
                j = 0;
            } else {
                j++;
            }
        }

        return decrypted_buffer;
    }

    std::map<std::string, entry_t> decrypt_entries(const std::vector<encrypted_entry_t> &encrypted_entries,
                                                   const std::string &key) {
        std::map<std::string, entry_t> entries;
        for (auto const &entry: encrypted_entries) {
            entries.try_emplace(entry.name, entry.name, decrypt_acd_buffer(entry.data, key));
        }

        return entries;
    }

    std::vector<int32_t> encrypt_acd_buffer(const std::vector<char> &plain_buffer, const std::string &key) {
        std::vector<int32_t> encrypted_buffer;
        encrypted_buffer.reserve(plain_buffer.size());

        int j = 0;
        for (const char i: plain_buffer) {
            int k = i + key[j];
            encrypted_buffer.push_back(k >= 256 ? k - 256 : k);
            if (j == key.size() - 1) {
                j = 0;
            } else {
                j++;
            }
        }

        return encrypted_buffer;
    }

    std::vector<encrypted_entry_t> encrypt_entries(const std::vector<entry_t> &plain_entries, const std::string &key) {
        std::vector<encrypted_entry_t> entries;
        entries.reserve(plain_entries.size());
        for (auto const &entry: plain_entries) {
            entries.emplace_back(entry.name, encrypt_acd_buffer(entry.data, key));
        }

        return entries;
    }

    void unpack_acd(const std::string &acd_path, const std::string &data_path, const std::string &key) {
        auto reader = AcdReader(acd_path);
        auto encrypted_entries = reader.get_encrypted_entries();
        std::map<std::string, entry_t> decrypted_entries = decrypt_entries(encrypted_entries, key);
        // todo: write out
        if (!std::filesystem::exists(data_path)) {
            throw std::runtime_error("Specified data directory does not exist");
        }

        for (auto const &[filename, entry]: decrypted_entries) {
            std::string file_path = data_path;
            file_path.append("/");
            file_path.append(entry.name);
            BasicIO::write_file(file_path, entry.data);
        }
    }

    void pack_acd(const std::string &data_path, const std::string &acd_path, const std::string &key) {
        auto ofs = std::fstream(acd_path, std::ios_base::out | std::ios_base::binary);
        for (auto const &dir_entry: std::filesystem::directory_iterator{data_path}) {
            std::filesystem::path name = dir_entry.path().filename();
            BasicIO::write_32bit_string(ofs, name.string());
            std::vector<char> plain_data = BasicIO::read_file(dir_entry.path().string());
            std::vector<int32_t> encrypted_data = encrypt_acd_buffer(plain_data, key);
            BasicIO::write_buffer(ofs, reinterpret_cast<char *>(encrypted_data.data()),
                                  encrypted_data.size() * sizeof(int32_t));
        }
        ofs.flush();
        ofs.close();
    }

    uint8_t int_to_byte(int value) { return (uint8_t) ((value % 256 + 256) % 256); }

    /**
     * Converts car name to key of format: 000-000-000-000-000-000-000-000
     */
    std::string get_key(const std::string &car_name) {

        std::string lowered_name = car_name;
        std::transform(lowered_name.begin(), lowered_name.end(), lowered_name.begin(),
                       [](unsigned char c) { return std::tolower(c); });

        uint8_t octets[8] = {0, 0, 0, 0, 0, 0, 0, 0};

        /** Octet 1
         */
        int aggregate_seed = 0;
        for (char &c: lowered_name) {
            aggregate_seed += c;
        }

        octets[0] = int_to_byte(aggregate_seed);

        /** Octet 2
         */
        int num = 0;
        for (int i = 0; i < lowered_name.length() - 1; i += 2) {
            num = (num * lowered_name[i]) - lowered_name[i + 1];
        }

        octets[1] = int_to_byte(num);

        /** Octet 3
         */
        num = 0;
        for (int i = 1; i < lowered_name.length() - 3; i += 3) {
            num *= lowered_name[i];
            num /= lowered_name[i + 1] + 27;
            num += -27 - lowered_name[i - 1];
        }
        octets[2] = int_to_byte(num);

        /** Octet 4
         */
        num = 5763;
        for (int i = 1; i < lowered_name.length(); i++) {
            num -= lowered_name[i];
        }
        octets[3] = int_to_byte(num);

        /** Octet 5
         */
        num = 66;
        for (int i = 1; i < lowered_name.length() - 4; i += 4) {
            num = (lowered_name[i] + 15) * num * (lowered_name[i - 1] + 15) + 22;
        }
        octets[4] = int_to_byte(num);

        /** Octet 6
         */
        num = 101;
        for (int i = 0; i < lowered_name.length() - 2; i += 2) {
            num -= lowered_name[i];
        }
        octets[5] = int_to_byte(num);

        /** Octet 7
        */
        num = 171;
        for (int i = 0; i < lowered_name.length() - 2; i += 2) {
            num %= (int) lowered_name[i];
        }
        octets[6] = int_to_byte(num);

        /** Octet 8
        */
        num = 171;
        for (int i = 0; i < lowered_name.length() - 1; i++) {
            num = num / (int) lowered_name[i] + lowered_name[i + 1];
        }
        octets[7] = int_to_byte(num);

        std::string result;

        bool first = true;
        for (uint8_t octet: octets) {
            if (!first) {
                result += "-";
            } else {
                first = false;
            }
            result += std::to_string(octet);
        }

        return result;
    }
} // namespace AcdUtils
