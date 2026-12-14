#include <array>
#include <cstdint>
#include <iostream>
#include <map>
#include <algorithm>
#include <unordered_map>
#include <vector>

constexpr unsigned char rawInputData[]
{
#embed "input.txt"
};

constexpr int decodeColourChar(unsigned char colourChar)
{
    switch(colourChar)
    {
        case 'r':
            return 1;
        case 'o':
            return 2;
        case 'y':
            return 3;
        case 'g':
            return 4;
        case 'b':
            return 5;
        case 'v':
            return 6;
        default:
            return 0;
    }
}

constexpr int loopingDistanceFrom(int start, int end)
{
    int distance = end - start;

    if(distance <= 0)
    {
        distance += 6;
    }

    return distance;
}

constexpr uint32_t calculateTotalDistance()
{
    uint32_t totalDistance = 0;
    int lastVal = 1;

    for(size_t inputIndex = 0; inputIndex < sizeof(rawInputData); ++inputIndex)
    {
        const int decodedVal = decodeColourChar(rawInputData[inputIndex]);

        totalDistance += loopingDistanceFrom(lastVal, decodedVal);

        lastVal = decodedVal;
    }

    return totalDistance;
}

constexpr uint32_t firstResult = calculateTotalDistance();

constexpr std::array<std::pair<unsigned char, int>, 6> createHistogram()
{
    std::array<std::pair<unsigned char, int>, 6> histogram{
        std::make_pair('r', 0),
        std::make_pair('o', 0),
        std::make_pair('y', 0),
        std::make_pair('g', 0),
        std::make_pair('b', 0),
        std::make_pair('v', 0)
    };

    for(size_t inputIndex = 0; inputIndex < sizeof(rawInputData); ++inputIndex)
    {
        const unsigned char colourVal = rawInputData[inputIndex];

        const auto foundBinIt = std::ranges::find_if(histogram, [colourVal](const std::pair<unsigned char, int>& compBin)
        {
            return compBin.first == colourVal;
        });

        if(foundBinIt == histogram.end())
        {
            continue;
        }

        foundBinIt->second++;
    }

    return histogram;
}

constexpr size_t getMaxDistance()
{
    std::array<std::pair<unsigned char, int>, 6> histogram = createHistogram();
    std::vector<unsigned char> usedColours;

    unsigned char currentColVal = decodeColourChar('r');

    size_t totalDistance = 0;

    while(usedColours.size() != histogram.size())
    {
        const auto maxDisIt = std::ranges::max_element(histogram, [&usedColours, currentColVal](const std::pair<unsigned char, int>& first, const std::pair<unsigned char, int>& second)
        {
            if(std::ranges::find(usedColours, first.first) != usedColours.end())
            {
                return true;
            }
            else if(std::ranges::find(usedColours, second.first) != usedColours.end())
            {
                return false;
            }

            return loopingDistanceFrom(currentColVal, decodeColourChar(first.first)) < loopingDistanceFrom(currentColVal, decodeColourChar(second.first));
        });

        totalDistance += loopingDistanceFrom(currentColVal, decodeColourChar(maxDisIt->first));
        totalDistance += (maxDisIt->second - 1) * 6;

        currentColVal = decodeColourChar(maxDisIt->first);
        usedColours.push_back(maxDisIt->first);
    }

    return totalDistance;
}

constexpr size_t secondResult = getMaxDistance();

int main(int argc, char* argv[])
{
    std::cout << "First res: " << firstResult << std::endl << "Second result: " << secondResult << std::endl;

    return 0;
}