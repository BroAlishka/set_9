#include "StringAlgorithms.hpp"

#include <filesystem>

int main()
{
    try
    {
        std::filesystem::create_directories("solutions/A1");

        StringSortTester tester;
        auto results = tester.runExperiments();

        tester.writeCsv("solutions/A1/results.csv", results);

        std::vector<StringSortTester::Result> quickResults;
        for (const auto &result : results)
        {
            if (result.n == StringGenerator::kMaxSize)
            {
                quickResults.push_back(result);
            }
        }

        tester.writeCsv("solutions/A1/quick_results.csv", quickResults);

        std::cout << "Results written to solutions/A1/results.csv and solutions/A1/quick_results.csv\n";
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}