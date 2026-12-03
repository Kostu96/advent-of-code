#include <common.hpp>

#include <iostream>
#include <vector>
#include <sstream>
#include <map>
#include <algorithm>
#include <limits>
#include <cstdint>

namespace {

class MapOfRanges
{
public:
    MapOfRanges() = default;

    void add(uint32_t srcStart, uint32_t dstStart, uint32_t length) {
        Range range{ srcStart, dstStart, length };
        if (m_ranges.empty()) m_ranges.push_back(range);
        else {
            auto it = m_ranges.begin();
            for (; it != m_ranges.end(); it++)
                if (it->srcStart > range.srcStart)
                    break;

            m_ranges.insert(it, range);
        }
    }

    uint32_t convert(uint32_t number) {
        for (auto& range : m_ranges) {
            if (number >= range.srcStart && number < static_cast<uint64_t>(range.srcStart) + range.length)
                return range.dstStart + (number - range.srcStart);
        }

        return number;
    }

    struct Interval { uint64_t start, end; }; // [start, end)

    std::vector<Interval> convert(const std::vector<Interval>& input) const {
        std::vector<Interval> output;
        for (auto in : input) {
            auto cur = in.start;
            for (auto& r : m_ranges) {
                uint64_t rs = r.srcStart;
                uint64_t re = rs + r.length;
                if (re <= cur) continue;
                if (rs >= in.end) break;
                if (cur < rs) {
                    output.push_back({ cur, rs });
                    cur = rs;
                }
                auto stop = std::min(re, in.end);
                output.push_back({ cur - rs + r.dstStart, stop - rs + r.dstStart });
                cur = stop;
                if (cur >= in.end) break;
            }
            if (cur < in.end)
                output.push_back({ cur, in.end });
        }
        return output;
    }

    void print() {
        for (auto& range : m_ranges) {
            std::cout << range.srcStart << '\n';
        }
    }

    MapOfRanges(const MapOfRanges&) = delete;
    MapOfRanges& operator=(const MapOfRanges&) = delete;
private:
    struct Range {
        uint32_t srcStart;
        uint32_t dstStart;
        uint32_t length;
    };

    std::vector<Range> m_ranges;
};

std::vector<uint32_t> seeds;
MapOfRanges seedToSoil;
MapOfRanges soilToFertilizer;
MapOfRanges fertilizerToWater;
MapOfRanges waterToLight;
MapOfRanges lightToTemperature;
MapOfRanges temperatureToHumidity;
MapOfRanges humidityToLocation;

uint32_t part1() {
    const auto input = read_file_as_string();
    std::stringstream stream;
    uint32_t number;
    std::string str;

    auto pos1 = input.find_first_of(':');
    auto pos2 = input.find_first_of('\n', pos1);
    str = input.substr(pos1 + 2, pos2 - pos1 - 2);
    stream.clear();
    stream.str(str);
    while (stream >> number)
        seeds.push_back(number);

    pos1 = input.find_first_of(':', pos2);
    pos2 = input.find_first_of('s', pos1);
    str = input.substr(pos1 + 2, pos2 - pos1 - 4);
    stream.clear();
    stream.str(str);
    while (stream >> number) {
        uint32_t dst_start = number;
        uint32_t src_start, length;
        stream >> src_start >> length;
        seedToSoil.add(src_start, dst_start, length);
    }

    pos1 = input.find_first_of(':', pos2);
    pos2 = input.find_first_of('f', pos1);
    str = input.substr(pos1 + 2, pos2 - pos1 - 4);
    stream.clear();
    stream.str(str);
    while (stream >> number) {
        uint32_t dst_start = number;
        uint32_t src_start, length;
        stream >> src_start >> length;
        soilToFertilizer.add(src_start, dst_start, length);
    }

    pos1 = input.find_first_of(':', pos2);
    pos2 = input.find_first_of('w', pos1);
    str = input.substr(pos1 + 2, pos2 - pos1 - 4);
    stream.clear();
    stream.str(str);
    while (stream >> number) {
        uint32_t dst_start = number;
        uint32_t src_start, length;
        stream >> src_start >> length;
        fertilizerToWater.add(src_start, dst_start, length);
    }

    pos1 = input.find_first_of(':', pos2);
    pos2 = input.find_first_of('l', pos1);
    str = input.substr(pos1 + 2, pos2 - pos1 - 4);
    stream.clear();
    stream.str(str);
    while (stream >> number) {
        uint32_t dst_start = number;
        uint32_t src_start, length;
        stream >> src_start >> length;
        waterToLight.add(src_start, dst_start, length);
    }

    pos1 = input.find_first_of(':', pos2);
    pos2 = input.find_first_of('t', pos1);
    str = input.substr(pos1 + 2, pos2 - pos1 - 4);
    stream.clear();
    stream.str(str);
    while (stream >> number) {
        uint32_t dst_start = number;
        uint32_t src_start, length;
        stream >> src_start >> length;
        lightToTemperature.add(src_start, dst_start, length);
    }

    pos1 = input.find_first_of(':', pos2);
    pos2 = input.find_first_of('h', pos1);
    str = input.substr(pos1 + 2, pos2 - pos1 - 4);
    stream.clear();
    stream.str(str);
    while (stream >> number) {
        uint32_t dst_start = number;
        uint32_t src_start, length;
        stream >> src_start >> length;
        temperatureToHumidity.add(src_start, dst_start, length);
    }

    pos1 = input.find_first_of(':', pos2);
    str = input.substr(pos1 + 2);
    stream.clear();
    stream.str(str);
    while (stream >> number) {
        uint32_t dst_start = number;
        uint32_t src_start, length;
        stream >> src_start >> length;
        humidityToLocation.add(src_start, dst_start, length);
    }

    uint32_t closest = std::numeric_limits<uint32_t>::max();
    for (auto seed : seeds) {
        auto soil = seedToSoil.convert(seed);
        auto fertilizer = soilToFertilizer.convert(soil);
        auto water = fertilizerToWater.convert(fertilizer);
        auto light = waterToLight.convert(water);
        auto temperature = lightToTemperature.convert(light);
        auto humidity = temperatureToHumidity.convert(temperature);
        auto location = humidityToLocation.convert(humidity);
        if (location < closest)
            closest = location;
    }

    return closest;
}

uint64_t part2() {
    using Interval = MapOfRanges::Interval;
    std::vector<Interval> current;
    for (size_t i = 0; i + 1 < seeds.size(); i += 2)
        current.push_back({ seeds[i], static_cast<uint64_t>(seeds[i]) + seeds[i + 1] });

    for (auto* map : { &seedToSoil, &soilToFertilizer, &fertilizerToWater, &waterToLight,
                       &lightToTemperature, &temperatureToHumidity, &humidityToLocation })
        current = map->convert(current);

    uint64_t closest = std::numeric_limits<uint64_t>::max();
    for (auto& iv : current)
        closest = std::min(closest, iv.start);

    return closest;
}

}

int main() {
    std::cout << "part1: " << part1() << '\n';
    std::cout << "part2: " << part2() << '\n';

    return 0;
}
