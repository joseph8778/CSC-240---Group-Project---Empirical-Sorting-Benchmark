#include "DataSet.h"
#include "SortMetrics.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
enum class SortAlgorithm
{
    Insertion,
    Merge,
    Quick,
    Heap
};

struct Dataset
{
    const char* name;
    const DynamicArray* values;
};

const char* algorithmName(SortAlgorithm algorithm)
{
    switch (algorithm)
    {
    case SortAlgorithm::Insertion:
        return "Insertion";
    case SortAlgorithm::Merge:
        return "Merge";
    case SortAlgorithm::Quick:
        return "Quick";
    case SortAlgorithm::Heap:
        return "Heap";
    }

    throw std::invalid_argument("Unknown sorting algorithm.");
}

void sortData(SortMetrics& metrics, DynamicArray& data, SortAlgorithm algorithm)
{
    switch (algorithm)
    {
    case SortAlgorithm::Insertion:
        metrics.insertionSort(data);
        break;
    case SortAlgorithm::Merge:
        metrics.mergeSort(data); // Member C (Zhangze L): declare and implement SortMetrics::mergeSort
        break;
    case SortAlgorithm::Quick:
        metrics.quickSort(data); // Member D (Yixuan D): declare and implement SortMetrics::quickSort
        break;
    case SortAlgorithm::Heap:
        metrics.heapSort(data); // Member C (Zhangze L): declare and implement SortMetrics::heapSort and implement HeapType::extractMax.
        break;
    }
}

void runBenchmark(std::ofstream& csv, SortAlgorithm algorithm,
                  const Dataset& dataset, int size)
{
    // Each run sorts a deep copy so the source distribution remains unchanged.
    DynamicArray workingData(*dataset.values); // Member C (Zhangze L): define DynamicArray's copy constructor in DynamicArray.cpp; each sort needs an independent deep copy.
    SortMetrics metrics;
    sortData(metrics, workingData, algorithm);

    for (int index = 1; index < workingData.size(); ++index)
    {
        if (workingData.get(index - 1) > workingData.get(index))
        {
            throw std::runtime_error(std::string(algorithmName(algorithm)) +
                                     " did not sort the " + dataset.name +
                                     " dataset.");
        }
    }

    const double elapsedMilliseconds = metrics.elapsedMilliseconds();
    csv << algorithmName(algorithm) << ',' << dataset.name << ',' << size << ','
        << elapsedMilliseconds << ',' << metrics.comparisonCount() << ','
        << metrics.swapCount() << '\n';
    if (!csv)
    {
        throw std::runtime_error("Failed while writing benchmark_results.csv.");
    }

    std::cout << std::left << std::setw(12) << algorithmName(algorithm)
              << std::setw(16) << dataset.name
              << std::right << std::setw(8) << size
              << std::setw(14) << elapsedMilliseconds
              << std::setw(16) << metrics.comparisonCount()
              << std::setw(12) << metrics.swapCount() << '\n';
}
}

int main()
{
    try
    {
        const SortAlgorithm algorithms[] = {
            SortAlgorithm::Insertion,
            SortAlgorithm::Merge,
            SortAlgorithm::Quick,
            SortAlgorithm::Heap
        };
        const int sizes[] = {1000, 10000, 100000};

        std::ofstream csv("benchmark_results.csv", std::ios::out | std::ios::trunc);
        if (!csv)
        {
            throw std::runtime_error("Could not open benchmark_results.csv for writing.");
        }

        csv << "algorithm,dataset,size,elapsed_ms,comparisons,swaps\n";
        csv << std::fixed << std::setprecision(3);
        std::cout << std::left << std::setw(12) << "Algorithm"
                  << std::setw(16) << "Dataset"
                  << std::right << std::setw(8) << "N"
                  << std::setw(14) << "Time (ms)"
                  << std::setw(16) << "Comparisons"
                  << std::setw(12) << "Swaps" << '\n';
        std::cout << std::fixed << std::setprecision(3);

        for (int size : sizes)
        {
            DynamicArray randomData = DataSet::generateRandom(size);
            DynamicArray nearlySortedData = DataSet::generateNearlySorted(size);
            DynamicArray reversedData = DataSet::generateReverseSorted(size);

            if (randomData.size() != size || nearlySortedData.size() != size ||
                reversedData.size() != size)
            {
                throw std::runtime_error("A generated dataset has an incorrect size.");
            }

            const Dataset datasets[] = {
                {"Random", &randomData},
                {"Nearly-sorted", &nearlySortedData},
                {"Reversed", &reversedData}
            };

            for (const Dataset& dataset : datasets)
            {
                for (SortAlgorithm algorithm : algorithms)
                {
                    runBenchmark(csv, algorithm, dataset, size);
                }
            }
        }

        csv.flush();
        if (!csv)
        {
            throw std::runtime_error("Failed while completing benchmark_results.csv.");
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << "Benchmark failed: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
