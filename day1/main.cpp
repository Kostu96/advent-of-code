#include "common.hpp"

#include <array>
#include <fstream>
#include <iostream>
#include <print>
#include <unordered_map>

namespace {

std::vector<uint32_t> read_file_as_numbers(const std::string& path = "input.txt") {
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("cannot open " + path);

    std::vector<uint32_t> numbers;
    for (std::string line; std::getline(file, line);)
        numbers.push_back(std::stoul(line));

    return numbers;
}

}

int main()
{
    const auto ids = read_file_as_numbers();
    std::cout << "Read " << ids.size() << " ids\n";

    std::unordered_map<uint32_t, uint32_t> freq_map;
    for (uint32_t id : ids) {
        freq_map[id]++;
    }
    
    {
        std::array<std::pair<uint32_t, uint32_t>, 3> max{};
        for (const auto& p : freq_map) {
            if (p.second > max[0].second) {
                max[2] = max[1];
                max[1] = max[0];
                max[0] = p;
            }
            else if (p.second > max[1].second) {
                max[2] = max[1];
                max[1] = p;
            }
            else if (p.second > max[2].second) {
                max[2] = p;
            }
        }

        uint32_t answer1 = max[0].first * max[1].first * max[2].first;
        std::println("Answer 1: {}", answer1);
    }

    {
        std::array<std::pair<uint32_t, uint32_t>, 3> min{};
        for (auto& m : min) {
            m.second = std::numeric_limits<uint32_t>::max();
        }
        for (const auto& p : freq_map) {
            if (p.second < min[0].second) {
                min[2] = min[1];
                min[1] = min[0];
                min[0] = p;
            }
            else if (p.second < min[1].second) {
                min[2] = min[1];
                min[1] = p;
            }
            else if (p.second < min[2].second) {
                min[2] = p;
            }
        }

        uint32_t answer2 = min[0].first * min[1].first * min[2].first;
        std::println("Answer 2: {}", answer2);
    }
}
