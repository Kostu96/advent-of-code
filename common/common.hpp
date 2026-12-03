#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

std::string read_file_as_string(const std::filesystem::path& path = "input.txt");

std::vector<std::string> read_file_lines_as_strings(const std::filesystem::path& path = "input.txt");

template<typename Collection>
auto get_frequency(const Collection& collection) {
    using Key = typename Collection::value_type;

    std::unordered_map<Key, uint32_t> frequency;
    for (const auto& element : collection) {
        ++frequency[element];
    }

    return frequency;
}
