#include "common.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>

std::string read_file(const std::filesystem::path& path)
{
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("cannot open " + path.string());

    return std::string(std::istreambuf_iterator<char>(file),
                       std::istreambuf_iterator<char>());
}
