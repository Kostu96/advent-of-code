#include "common.hpp"

#include <print>

int main() {
    const auto map = read_file_lines_as_strings();
    size_t height = map.size();
    size_t width = map.begin()->size();
    std::println("Map: {}x{}", width, height);
    if (width != height) {
        throw std::runtime_error("Map is not square!");
    }

    {
        size_t total = 0;
        for (size_t local_size = 1; local_size < width; ++local_size) {
            for (size_t y0 = 0, y1 = local_size; y1 < height; ++y0, ++y1) {
                for (size_t x0 = 0, x1 = local_size; x1 < width; ++x0, ++x1) {
                    if (map[y0][x0] == '#' && map[y0][x1] == '#' && map[y1][x0] == '#' && map[y1][x1] == '#') {
                        ++total;
                    }
                }
            }
        }

        std::println("Answer 1: {}", total);
    }

    {
        size_t total = 0;
        for (size_t local_size = 1; local_size < width; ++local_size) {
            for (size_t y0 = 0, y1 = local_size; y1 < height; ++y0, ++y1) {
                for (size_t x0 = 0, x1 = local_size; x1 < width; ++x0, ++x1) {
                    for (size_t rotation = 0; rotation < local_size; ++rotation) {
                        if (map[y0][x0 + rotation] == '#' && map[y0 + rotation][x1] == '#' && map[y1 - rotation][x0] == '#' && map[y1][x1 - rotation] == '#') {
                            ++total;
                        }
                    }
                }
            }
        }

        std::println("Answer 2: {}", total);
    }

    return 0;
}
