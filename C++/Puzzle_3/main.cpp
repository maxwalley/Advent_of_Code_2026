#include <cstddef>
#include <cstdint>
#include <iostream>
#include <type_traits>
#include <utility>
#include <vector>
#include <span>
#include <meta>
#include <ranges>
#include <functional>
#include <algorithm>

constexpr unsigned char rawInputData[]
{
#embed "input.txt"
};

constexpr std::vector<std::pair<uint32_t, uint32_t>> getTreePositions()
{
    std::vector<std::pair<uint32_t, uint32_t>> treePositions;

    uint32_t colIndex = 0;
    uint32_t rowIndex = 0;

    for(size_t inputCharIndex = 0; inputCharIndex < sizeof(rawInputData); ++inputCharIndex)
    {
        const unsigned char inputChar = rawInputData[inputCharIndex];

        if(inputChar == '#')
        {
            treePositions.push_back(std::make_pair(rowIndex, colIndex));
            ++colIndex;
        }
        else if(inputChar == '\n')
        {
            ++rowIndex;
            colIndex = 0;
        }
        else 
        {
            ++colIndex;
        }
    }

    return treePositions;
}

constexpr std::span<const std::pair<uint32_t, uint32_t>> treePositions = std::define_static_array(getTreePositions());

constexpr size_t getNumStraightSquares()
{
    size_t numSquares = 0;

    for(size_t positionIndex = 0; positionIndex < treePositions.size(); ++positionIndex)
    {
        const std::pair<uint32_t, uint32_t> position = treePositions[positionIndex];

        const auto samePositionOnAxis = [&position](bool vertical, const std::pair<uint32_t, uint32_t>& comp)
        {
            if(vertical)
            {
                return comp.first == position.first;
            }
            else 
            {
                return comp.second == position.second;
            }
        };

        const auto filterAxis = [](bool vertical, const std::pair<uint32_t, uint32_t>& position)
        {
            if(vertical)
            {
                return position.first;
            }
            else
            {
                return position.second;
            }
        };

        auto compHorizontalPositions = treePositions | std::views::drop(positionIndex + 1) | std::views::filter(std::bind_front(samePositionOnAxis, true)) | std::views::transform(std::bind_front(filterAxis, false));
        auto compVerticalPositions = treePositions | std::views::drop(positionIndex + 1) | std::views::filter(std::bind_front(samePositionOnAxis, false)) | std::views::transform(std::bind_front(filterAxis, true));

        numSquares += std::ranges::count_if(compHorizontalPositions, [&position, &compVerticalPositions, &positionIndex](const uint32_t adjascentHorizontalPosition)
        {
            const uint32_t horizontalDistance = adjascentHorizontalPosition - position.second;
            const uint32_t adjascentVerticalPosition = position.first + horizontalDistance;

            if(std::ranges::binary_search(compVerticalPositions, adjascentVerticalPosition))
            {
                const std::pair<uint32_t, uint32_t> bottomRightConrnerPosition = std::make_pair(adjascentVerticalPosition, adjascentHorizontalPosition);

                return std::ranges::binary_search(treePositions.subspan(positionIndex), bottomRightConrnerPosition);
            }

            return false;
        });
    }

    return numSquares;
}

constexpr size_t numStraightSquares = getNumStraightSquares();

constexpr size_t getNumRotatedSquares()
{
    size_t numSquares = 0;

    for(size_t positionIndex = 0; positionIndex < treePositions.size(); ++positionIndex)
    {
        const std::pair<uint32_t, uint32_t> position = treePositions[positionIndex];

        for(size_t compPositionIndex = positionIndex + 1; compPositionIndex < treePositions.size(); ++compPositionIndex)
        {
            const std::pair<uint32_t, uint32_t> compPosition = treePositions[compPositionIndex];

            if(position.first >= compPosition.first || position.second > compPosition.second)
            {
                continue;
            }

            const uint32_t verticalDifference = compPosition.first - position.first;
            const uint32_t horizontalDifference = compPosition.second - position.second;

            const std::pair<uint32_t, uint32_t> bottomLeftCorner = std::make_pair(position.first + horizontalDifference, position.second - verticalDifference);
            const std::pair<uint32_t, uint32_t> bottomRightCorner = std::make_pair(bottomLeftCorner.first + verticalDifference, bottomLeftCorner.second + horizontalDifference);

            if(std::ranges::binary_search(treePositions, bottomLeftCorner) && std::ranges::binary_search(treePositions, bottomRightCorner))
            {
                ++numSquares;
            }
        }
    }

    return numSquares;
}

constexpr size_t numRotatedSquares = getNumRotatedSquares();

int main(int argc, char* argv[])
{
    std::cout << "Part one solution: " << numStraightSquares << std::endl;
    std::cout << "Part two solution: " << numRotatedSquares << std::endl;
}