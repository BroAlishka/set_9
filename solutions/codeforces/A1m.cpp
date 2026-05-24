#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

struct LcpString {
    string value;
    size_t lcp = 0;
};

pair<int, size_t> lcpCompare(const string& a, const string& b, size_t knownPrefix) {
    size_t i = knownPrefix;
    while (i < a.size() && i < b.size()) {
        if (a[i] < b[i]) return {-1, i};
        if (a[i] > b[i]) return {1, i};
        ++i;
    }
    if (a.size() == b.size()) return {0, i};
    return {a.size() < b.size() ? -1 : 1, i};
}

void stringMerge(vector<LcpString>& a, vector<LcpString>& aux, int l, int m, int r) {
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        if (a[i].lcp > a[j].lcp) {
            aux[k++] = std::move(a[i++]);
        } else if (a[i].lcp < a[j].lcp) {
            aux[k++] = std::move(a[j++]);
        } else {
            auto [order, lcp] = lcpCompare(a[i].value, a[j].value, a[i].lcp);
            if (order <= 0) {
                aux[k++] = std::move(a[i++]);
                if (j < r) a[j].lcp = lcp;
            } else {
                aux[k++] = std::move(a[j++]);
                if (i < m) a[i].lcp = lcp;
            }
        }
    }
    while (i < m) aux[k++] = std::move(a[i++]);
    while (j < r) aux[k++] = std::move(a[j++]);
}

void stringMergeSort(vector<LcpString>& a, vector<LcpString>& aux, int l, int r) {
    if (r - l <= 1) return;
    int m = l + (r - l) / 2;
    stringMergeSort(a, aux, l, m);
    stringMergeSort(a, aux, m, r);
    stringMerge(a, aux, l, m, r);
    for (int i = l; i < r; ++i) a[i] = std::move(aux[i]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<LcpString> a(n), aux(n);
    for (auto& item : a) cin >> item.value;
    stringMergeSort(a, aux, 0, n);
    for (const auto& item : a) cout << item.value << '\n';
}
