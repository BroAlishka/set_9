#pragma once

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct SortStats {
    long long charComparisons = 0;
};

inline int charAtCounted(const std::string& s, int d, SortStats& stats) {
    if (d < static_cast<int>(s.size())) {
        ++stats.charComparisons;
        return static_cast<unsigned char>(s[d]);
    }
    return -1;
}

inline int lexCompare(const std::string& a, const std::string& b, SortStats& stats, std::size_t start = 0) {
    std::size_t i = start;
    while (i < a.size() && i < b.size()) {
        ++stats.charComparisons;
        if (a[i] < b[i]) return -1;
        if (a[i] > b[i]) return 1;
        ++i;
    }
    if (a.size() == b.size()) return 0;
    return a.size() < b.size() ? -1 : 1;
}

inline std::size_t lcpCounted(const std::string& a, const std::string& b, SortStats& stats) {
    std::size_t i = 0;
    while (i < a.size() && i < b.size()) {
        ++stats.charComparisons;
        if (a[i] != b[i]) break;
        ++i;
    }
    return i;
}

inline std::pair<int, std::size_t> lcpCompare(const std::string& a, const std::string& b,
                                              std::size_t knownPrefix, SortStats& stats) {
    std::size_t i = knownPrefix;
    while (i < a.size() && i < b.size()) {
        ++stats.charComparisons;
        if (a[i] < b[i]) return {-1, i};
        if (a[i] > b[i]) return {1, i};
        ++i;
    }
    if (a.size() == b.size()) return {0, i};
    return {a.size() < b.size() ? -1 : 1, i};
}

class StringGenerator {
public:
    static constexpr int kMinLength = 10;
    static constexpr int kMaxLength = 200;
    static constexpr int kMaxSize = 3000;

    explicit StringGenerator(std::uint32_t seed = 42) : rng_(seed) {
        alphabet_.reserve(75);
        for (char c = 'A'; c <= 'Z'; ++c) alphabet_.push_back(c);
        for (char c = 'a'; c <= 'z'; ++c) alphabet_.push_back(c);
        for (char c = '0'; c <= '9'; ++c) alphabet_.push_back(c);
        alphabet_ += "!@#%:;^&*()-.";
    }

    const std::string& alphabet() const {
        return alphabet_;
    }

    std::string randomString(int minLen = kMinLength, int maxLen = kMaxLength) {
        std::uniform_int_distribution<int> lenDist(minLen, maxLen);
        std::uniform_int_distribution<int> charDist(0, static_cast<int>(alphabet_.size()) - 1);
        int len = lenDist(rng_);
        std::string s;
        s.reserve(len);
        for (int i = 0; i < len; ++i) {
            s.push_back(alphabet_[charDist(rng_)]);
        }
        return s;
    }

    std::vector<std::string> randomArray(int n) {
        std::vector<std::string> data;
        data.reserve(n);
        for (int i = 0; i < n; ++i) data.push_back(randomString());
        return data;
    }

    std::vector<std::string> reverseSortedArray(int n) {
        auto data = randomArray(n);
        std::sort(data.begin(), data.end());
        std::reverse(data.begin(), data.end());
        return data;
    }

    std::vector<std::string> nearlySortedArray(int n) {
        auto data = randomArray(n);
        std::sort(data.begin(), data.end());
        int swaps = std::max(1, n / 25);
        std::uniform_int_distribution<int> posDist(0, n - 1);
        for (int i = 0; i < swaps; ++i) {
            std::swap(data[posDist(rng_)], data[posDist(rng_)]);
        }
        return data;
    }

    std::vector<std::string> commonPrefixArray(int n, int prefixLen = 40) {
        std::string prefix;
        prefix.reserve(prefixLen);
        std::uniform_int_distribution<int> charDist(0, static_cast<int>(alphabet_.size()) - 1);
        for (int i = 0; i < prefixLen; ++i) prefix.push_back(alphabet_[charDist(rng_)]);

        std::vector<std::string> data;
        data.reserve(n);
        for (int i = 0; i < n; ++i) {
            std::string tail = randomString(5, std::max(5, kMaxLength - prefixLen));
            data.push_back(prefix + tail);
        }
        return data;
    }

private:
    std::mt19937 rng_;
    std::string alphabet_;
};

class StringSorts {
public:
    static void quickSort(std::vector<std::string>& a, SortStats& stats) {
        if (!a.empty()) quickSort(a, 0, static_cast<int>(a.size()) - 1, stats);
    }

    static void mergeSort(std::vector<std::string>& a, SortStats& stats) {
        std::vector<std::string> aux(a.size());
        mergeSort(a, aux, 0, static_cast<int>(a.size()), stats);
    }

    static void stringQuickSort(std::vector<std::string>& a, SortStats& stats) {
        if (!a.empty()) stringQuickSort(a, 0, static_cast<int>(a.size()) - 1, 0, stats);
    }

    static void stringMergeSort(std::vector<std::string>& a, SortStats& stats) {
        std::vector<LcpString> items;
        items.reserve(a.size());
        for (auto& value : a) items.push_back({std::move(value), 0});

        std::vector<LcpString> aux(items.size());
        stringMergeSort(items, aux, 0, static_cast<int>(items.size()), stats);

        for (std::size_t i = 0; i < items.size(); ++i) {
            a[i] = std::move(items[i].value);
        }
    }

    static void msdRadixSort(std::vector<std::string>& a, SortStats& stats) {
        std::vector<std::string> aux(a.size());
        msdRadixSort(a, aux, 0, static_cast<int>(a.size()) - 1, 0, stats);
    }

    static void msdRadixQuickSort(std::vector<std::string>& a, SortStats& stats) {
        std::vector<std::string> aux(a.size());
        msdRadixQuickSort(a, aux, 0, static_cast<int>(a.size()) - 1, 0, stats);
    }

private:
    static constexpr int kRadix = 256;
    static constexpr int kAlphabetSize = 75;

    struct LcpString {
        std::string value;
        std::size_t lcp = 0;
    };

    static void quickSort(std::vector<std::string>& a, int left, int right, SortStats& stats) {
        int i = left;
        int j = right;
        std::string pivot = a[left + (right - left) / 2];
        while (i <= j) {
            while (lexCompare(a[i], pivot, stats) < 0) ++i;
            while (lexCompare(a[j], pivot, stats) > 0) --j;
            if (i <= j) {
                std::swap(a[i], a[j]);
                ++i;
                --j;
            }
        }
        if (left < j) quickSort(a, left, j, stats);
        if (i < right) quickSort(a, i, right, stats);
    }

    static void mergeSort(std::vector<std::string>& a, std::vector<std::string>& aux, int left, int right, SortStats& stats) {
        if (right - left <= 1) return;
        int mid = left + (right - left) / 2;
        mergeSort(a, aux, left, mid, stats);
        mergeSort(a, aux, mid, right, stats);
        merge(a, aux, left, mid, right, stats, 0);
    }

    static void stringMergeSort(std::vector<LcpString>& a, std::vector<LcpString>& aux, int left, int right, SortStats& stats) {
        if (right - left <= 1) return;
        int mid = left + (right - left) / 2;
        stringMergeSort(a, aux, left, mid, stats);
        stringMergeSort(a, aux, mid, right, stats);
        stringMerge(a, aux, left, mid, right, stats);
        for (int p = left; p < right; ++p) a[p] = std::move(aux[p]);
    }

    static void stringMerge(std::vector<LcpString>& a, std::vector<LcpString>& aux, int left, int mid, int right,
                            SortStats& stats) {
        int i = left;
        int j = mid;
        int k = left;
        while (i < mid && j < right) {
            if (a[i].lcp > a[j].lcp) {
                aux[k++] = std::move(a[i++]);
            } else if (a[i].lcp < a[j].lcp) {
                aux[k++] = std::move(a[j++]);
            } else {
                auto [order, lcp] = lcpCompare(a[i].value, a[j].value, a[i].lcp, stats);
                if (order <= 0) {
                    aux[k++] = std::move(a[i++]);
                    if (j < right) a[j].lcp = lcp;
                } else {
                    aux[k++] = std::move(a[j++]);
                    if (i < mid) a[i].lcp = lcp;
                }
            }
        }
        while (i < mid) aux[k++] = std::move(a[i++]);
        while (j < right) aux[k++] = std::move(a[j++]);
    }

    static void merge(std::vector<std::string>& a, std::vector<std::string>& aux, int left, int mid, int right,
                      SortStats& stats, std::size_t knownPrefix) {
        int i = left;
        int j = mid;
        int k = left;
        while (i < mid && j < right) {
            if (lexCompare(a[i], a[j], stats, knownPrefix) <= 0) {
                aux[k++] = std::move(a[i++]);
            } else {
                aux[k++] = std::move(a[j++]);
            }
        }
        while (i < mid) aux[k++] = std::move(a[i++]);
        while (j < right) aux[k++] = std::move(a[j++]);
        for (int p = left; p < right; ++p) a[p] = std::move(aux[p]);
    }

    static void stringQuickSort(std::vector<std::string>& a, int left, int right, int d, SortStats& stats) {
        if (right <= left) return;
        int mid = left + (right - left) / 2;
        std::swap(a[left], a[mid]);

        int lt = left;
        int gt = right;
        int v = charAtCounted(a[left], d, stats);
        int i = left + 1;
        while (i <= gt) {
            int t = charAtCounted(a[i], d, stats);
            if (t < v) {
                std::swap(a[lt++], a[i++]);
            } else if (t > v) {
                std::swap(a[i], a[gt--]);
            } else {
                ++i;
            }
        }
        stringQuickSort(a, left, lt - 1, d, stats);
        if (v >= 0) stringQuickSort(a, lt, gt, d + 1, stats);
        stringQuickSort(a, gt + 1, right, d, stats);
    }

    static void msdRadixSort(std::vector<std::string>& a, std::vector<std::string>& aux, int left, int right, int d, SortStats& stats) {
        if (right <= left) return;

        std::vector<int> count(kRadix + 2, 0);
        std::vector<int> chars(right - left + 1);
        for (int i = left; i <= right; ++i) {
            int c = charAtCounted(a[i], d, stats);
            chars[i - left] = c;
            ++count[c + 2];
        }
        for (int r = 0; r < kRadix + 1; ++r) count[r + 1] += count[r];
        std::vector<int> starts = count;
        for (int i = left; i <= right; ++i) {
            int c = chars[i - left];
            aux[left + count[c + 1]++] = std::move(a[i]);
        }
        for (int i = left; i <= right; ++i) a[i] = std::move(aux[i]);
        for (int r = 0; r < kRadix; ++r) {
            int lo = left + starts[r + 1];
            int hi = left + starts[r + 2] - 1;
            if (lo < hi) msdRadixSort(a, aux, lo, hi, d + 1, stats);
        }
    }

    static void msdRadixQuickSort(std::vector<std::string>& a, std::vector<std::string>& aux, int left, int right, int d, SortStats& stats) {
        if (right <= left) return;
        if (right - left + 1 < kAlphabetSize) {
            stringQuickSort(a, left, right, d, stats);
            return;
        }

        std::vector<int> count(kRadix + 2, 0);
        std::vector<int> chars(right - left + 1);
        for (int i = left; i <= right; ++i) {
            int c = charAtCounted(a[i], d, stats);
            chars[i - left] = c;
            ++count[c + 2];
        }
        for (int r = 0; r < kRadix + 1; ++r) count[r + 1] += count[r];
        std::vector<int> starts = count;
        for (int i = left; i <= right; ++i) {
            int c = chars[i - left];
            aux[left + count[c + 1]++] = std::move(a[i]);
        }
        for (int i = left; i <= right; ++i) a[i] = std::move(aux[i]);
        for (int r = 0; r < kRadix; ++r) {
            int lo = left + starts[r + 1];
            int hi = left + starts[r + 2] - 1;
            if (lo < hi) msdRadixQuickSort(a, aux, lo, hi, d + 1, stats);
        }
    }
};

class StringSortTester {
public:
    struct Result {
        std::string dataset;
        std::string algorithm;
        int n = 0;
        double timeMicroseconds = 0.0;
        long long charComparisons = 0;
    };

    using SortFunction = void (*)(std::vector<std::string>&, SortStats&);

    Result measure(const std::string& dataset, const std::string& algorithm, int n,
                   const std::vector<std::string>& source, SortFunction sortFunction) const {
        std::vector<std::string> data(source.begin(), source.begin() + n);
        SortStats stats;
        auto start = std::chrono::steady_clock::now();
        sortFunction(data, stats);
        auto finish = std::chrono::steady_clock::now();

        if (!std::is_sorted(data.begin(), data.end())) {
            throw std::runtime_error("algorithm produced unsorted result: " + algorithm);
        }

        std::chrono::duration<double, std::micro> elapsed = finish - start;
        return {dataset, algorithm, n, elapsed.count(), stats.charComparisons};
    }

    std::vector<Result> runExperiments(int repeats = 5, int step = 100, int maxN = StringGenerator::kMaxSize) const {
        std::vector<std::pair<std::string, SortFunction>> algorithms = {
            {"QuickSort", &StringSorts::quickSort},
            {"MergeSort", &StringSorts::mergeSort},
            {"StringQuickSort", &StringSorts::stringQuickSort},
            {"StringMergeSort", &StringSorts::stringMergeSort},
            {"MSDRadixSort", &StringSorts::msdRadixSort},
            {"MSDRadixQuickSort", &StringSorts::msdRadixQuickSort},
        };

        std::vector<Result> all;
        for (int repeat = 0; repeat < repeats; ++repeat) {
            StringGenerator generator(2026 + repeat);
            std::vector<std::pair<std::string, std::vector<std::string>>> datasets = {
                {"random", generator.randomArray(maxN)},
                {"reversed", generator.reverseSortedArray(maxN)},
                {"nearly_sorted", generator.nearlySortedArray(maxN)},
                {"common_prefix", generator.commonPrefixArray(maxN)},
            };

            for (const auto& [datasetName, data] : datasets) {
                for (int n = step; n <= maxN; n += step) {
                    for (const auto& [algorithmName, algorithm] : algorithms) {
                        all.push_back(measure(datasetName, algorithmName, n, data, algorithm));
                    }
                }
            }
        }
        return averageResults(all, repeats);
    }

    void writeCsv(const std::string& path, const std::vector<Result>& results) const {
        std::ofstream out(path);
        if (!out) throw std::runtime_error("cannot open output file: " + path);
        out << "dataset,algorithm,n,time_us,char_comparisons\n";
        out << std::fixed << std::setprecision(2);
        for (const auto& r : results) {
            out << r.dataset << ',' << r.algorithm << ',' << r.n << ','
                << r.timeMicroseconds << ',' << r.charComparisons << '\n';
        }
    }

private:
    static std::vector<Result> averageResults(std::vector<Result>& raw, int repeats) {
        std::sort(raw.begin(), raw.end(), [](const Result& a, const Result& b) {
            return std::tie(a.dataset, a.algorithm, a.n) < std::tie(b.dataset, b.algorithm, b.n);
        });

        std::vector<Result> averaged;
        for (std::size_t i = 0; i < raw.size();) {
            Result acc = raw[i];
            double timeSum = 0.0;
            long long cmpSum = 0;
            int count = 0;
            std::size_t j = i;
            while (j < raw.size() && raw[j].dataset == raw[i].dataset &&
                   raw[j].algorithm == raw[i].algorithm && raw[j].n == raw[i].n) {
                timeSum += raw[j].timeMicroseconds;
                cmpSum += raw[j].charComparisons;
                ++count;
                ++j;
            }
            acc.timeMicroseconds = timeSum / count;
            acc.charComparisons = cmpSum / count;
            averaged.push_back(acc);
            i = j;
        }
        (void)repeats;
        return averaged;
    }
};
