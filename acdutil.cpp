#include <argparse/argparse.hpp>
#include <filesystem>
#include <string>
#include <utils.h>

using std::cerr;
using std::endl;

int main(const int argc, char *argv[]) {
    std::string path_from;
    std::string path_to;
    std::string car_name;
    argparse::ArgumentParser program("acdutil");
    program.add_argument("car_name").help("car name to use for key generation").store_into(car_name);
    program.add_argument("path_from").help("source file").store_into(path_from);
    program.add_argument("path_to").help("destination file").store_into(path_to);

    auto &group = program.add_mutually_exclusive_group();
    group.add_argument("--unpack").flag().help("unpack the given ACD into a data folder");
    group.add_argument("--pack").flag().help("pack the given data folder into an ACD");

    try {
        program.parse_args(argc, argv);
    } catch (const std::exception &err) {
        cerr << err.what() << endl;
        cerr << program;
        return 2;
    }

    if (program.get<bool>("--unpack")) {
        if (!std::filesystem::exists(path_to)) {
            std::filesystem::create_directory(path_to);
        } else if (!std::filesystem::is_directory(path_to)) {
            cerr << "Data directory cannot be a file" << endl;
            return 1;
        }

        if (std::filesystem::is_directory(path_from)) {
            cerr << "ACD file cannot be a directory" << endl;
            return 1;
        }
        AcdUtils::unpack_acd(path_from, path_to, AcdUtils::get_key(car_name));

        return 0;
    } else if (program.get<bool>("--pack")) {
        if (std::filesystem::is_directory(path_to)) {
            cerr << "ACD file cannot be a directory" << endl;
            return 1;
        }
        if (!std::filesystem::is_directory(path_from)) {
            cerr << "Data directory cannot be a file" << endl;
            return 1;
        }
        AcdUtils::pack_acd(path_from, path_to, AcdUtils::get_key(car_name));

        return 0;
    }

    return -1;
}
