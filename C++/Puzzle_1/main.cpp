#include <algorithm>
#include <functional>
#include <iostream>
#include <array>
#include <charconv>
#include <vector>
#include <ranges>

constexpr char rawInputData[]
{
#embed "input.txt"
};

constexpr size_t countNumInputs()
{
    int numNewLines = 0;

    for(int index = 0; index < sizeof(rawInputData); ++index)
    {
        if(rawInputData[index] == '\n')
        {
            ++numNewLines;
        }
    }

    //+1 for the first line
    return numNewLines + 1;
}

constexpr size_t numInputValues = countNumInputs();

constexpr std::array<int, numInputValues> createInputData()
{
    std::array<int, numInputValues> createdData;

    int inputValIndex = 0;

    for(int currentStartIndex = 0; currentStartIndex < sizeof(rawInputData);)
    {
        int currentCompIndex = currentStartIndex;

        for(; currentCompIndex < sizeof(rawInputData) && rawInputData[currentCompIndex] != '\n'; ++currentCompIndex);

        int val{};
        std::from_chars(rawInputData + currentStartIndex, rawInputData + currentCompIndex, val);

        createdData[inputValIndex++] = val;

        currentStartIndex = currentCompIndex + 1;
    }

    return createdData;
}

constexpr std::array<int, numInputValues> inputData = createInputData();

constexpr int countNumUniqueVals()
{
    std::array<int, numInputValues> inputDataSorted = inputData;

    std::ranges::sort(inputDataSorted);

    size_t numCounted = 0;
    std::optional<int> previousVal = std::nullopt;

    std::ranges::for_each(inputDataSorted, [&](int val)
    {
        if(previousVal != val)
        {
            ++numCounted;
        }

        previousVal = val;
    });

    return numCounted;
}

constexpr int numUniqueVals = countNumUniqueVals();

constexpr std::array<std::pair<int, int>, numUniqueVals> createSortedHistogram()
{
    std::array<std::pair<int, int>, numUniqueVals> histogram;

    std::ranges::fill(histogram, std::make_pair(-1, -1));

    size_t nextFreeHistogramIndex = 0;

    std::ranges::for_each(inputData, [&histogram, &nextFreeHistogramIndex](int val)
    {
        const auto foundExistingBinIt = std::ranges::find_if(histogram, [val](const std::pair<int, int>& bin)
        {
            return bin.first == val;
        });

        if(foundExistingBinIt == histogram.end())
        {
            //static_assert(nextFreeHistogramIndex < histogram.size());
            histogram[nextFreeHistogramIndex] = std::make_pair(val, 1);
            ++nextFreeHistogramIndex;
        }
        else
        {
            ++(foundExistingBinIt->second);
        }
    });

    std::ranges::sort(histogram, [](const std::pair<int, int>& first, const std::pair<int, int>& second)
    {
        return first.second < second.second;
    });

    return histogram;
}

constexpr std::array<std::pair<int, int>, numUniqueVals> histogram = createSortedHistogram();

constexpr int getFirstResult()
{
    const auto flippedHistogramStart = histogram | std::views::reverse | std::views::take(3);

    return std::ranges::fold_left(flippedHistogramStart, 1, [](int acc, const std::pair<int, int>& x) 
    { 
        return x.first * acc; 
    });
}

constexpr int getSecondResult()
{
    const auto flippedHistogramStart = histogram | std::views::take(3);

    return std::ranges::fold_left(flippedHistogramStart, 1, [](int acc, const std::pair<int, int>& x) 
    { 
        return x.first * acc; 
    });
}

constexpr int firstResult = getFirstResult();
constexpr int secondResult = getSecondResult();

int main(int argc, char* argv[])
{
    std::cout << "First res: " << firstResult << std::endl << "Second result: " << secondResult << std::endl;

    return 0;
}