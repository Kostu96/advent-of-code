#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>

std::string read_file(const std::filesystem::path& path = "input.txt");

template<typename Collection>
auto get_frequency(const Collection& collection) {
    using Key = typename Collection::value_type;

    std::unordered_map<Key, uint32_t> frequency;
    for (const auto& element : collection) {
        ++frequency[element];
    }

    return frequency;
}
