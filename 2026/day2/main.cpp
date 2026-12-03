#include "common.hpp"

#include <print>
#include <unordered_map>

namespace {

const std::unordered_map<char, int> steps_map = {
    { 'r', 0 },
    { 'o', 1 },
    { 'y', 2 },
    { 'g', 3 },
    { 'b', 4 },
    { 'v', 5 }
};

}

int main()
{
    const auto program = read_file_as_string();

    {
        uint32_t distance = 0;
        for (char c : program) {
            if (c == '\n') break;

            int steps_from_r = distance % 6;
            int steps = steps_map.at(c);

            distance += steps - steps_from_r + (steps_from_r < steps ? 0 : 6);
        }

        std::println("Answer 1: {}", distance);
    }

    {
        auto freqency = get_frequency(program);

        uint32_t distance = 0;
        distance += 6 * freqency['r'];
        distance += 5 + 6 * (freqency['v'] - 1);
        distance += 5 + 6 * (freqency['b'] - 1);
        distance += 5 + 6 * (freqency['g'] - 1);
        distance += 5 + 6 * (freqency['y'] - 1);
        distance += 5 + 6 * (freqency['o'] - 1);

        // This would not work if any of the frequencies were 0
        std::println("Answer 2: {}", distance);
    }

    return 0;
}
