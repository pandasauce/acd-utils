#include <argparse/argparse.hpp>
#include <filesystem>
#include <string>
#include "AcdReader.h"

using std::cerr;
using std::cout;
using std::endl;

int main(const int argc, char *argv[]) {
    std::string acd_path;
    argparse::ArgumentParser program("acdls");
    program.add_argument("acd_path").help("path to acd to examine").store_into(acd_path);

    try {
        program.parse_args(argc, argv);
    } catch (const std::exception &err) {
        cerr << err.what() << endl;
        cerr << program;
        return 2;
    }

    if (!std::filesystem::exists(acd_path) || std::filesystem::is_directory(acd_path)) {
        cerr << "Path must be a valid file" << endl;
        return 1;
    }

    auto reader = AcdUtils::AcdReader(acd_path);
    auto entries = reader.get_encrypted_entries();
    for (auto const& entry : entries) {
        cout << entry.name << endl;
    }

    return 0;
}
