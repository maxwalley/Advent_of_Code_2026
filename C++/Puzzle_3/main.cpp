#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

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
    }

    return treePositions;
}

constexpr std::vector<std::pair<uint32_t, uint32_t>> treePositions = getTreePositions();

size_t getNumStraightSquares()
{
    return 0;
}

int main(int argc, char* argv[])
{
    std::cout << treePositions.size() << std::endl;
}