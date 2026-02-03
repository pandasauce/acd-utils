#ifndef TAKEADUMP_ACDUTILS_ACDREADER_H_
#define TAKEADUMP_ACDUTILS_ACDREADER_H_

#include <fstream>
#include <vector>
#include "utils.h"

namespace AcdUtils {
    class AcdReader {
    public:
        explicit AcdReader(const std::string &acd_path) :
            acd_path(acd_path), ifs(acd_path, std::ios_base::in | std::ios_base::binary) {
            ifs.seekg(0, std::ios::end);
            acd_sz = ifs.tellg();
            ifs.seekg(0);
        };

        std::vector<encrypted_entry_t> get_encrypted_entries();


    protected:
        std::string acd_path;
        std::streampos acd_sz;
        std::fstream ifs;
        std::vector<int32_t> read_encrypted_buffer();
    };

} // namespace AcdUtils

#endif // TAKEADUMP_ACDUTILS_ACDREADER_H_
