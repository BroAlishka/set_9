#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int R = 256;

int charAt(const string& s, int d) {
    return d < (int)s.size() ? (unsigned char)s[d] : -1;
}

void msdRadixSort(vector<string>& a, vector<string>& aux, int l, int r, int d) {
    if (r <= l) return;
    vector<int> cnt(R + 2, 0);
    vector<int> chars(r - l + 1);
    for (int i = l; i <= r; ++i) {
        int c = charAt(a[i], d);
        chars[i - l] = c;
        ++cnt[c + 2];
    }
    for (int i = 0; i < R + 1; ++i) cnt[i + 1] += cnt[i];
    vector<int> start = cnt;
    for (int i = l; i <= r; ++i) {
        int c = chars[i - l];
        aux[l + cnt[c + 1]++] = std::move(a[i]);
    }
    for (int i = l; i <= r; ++i) a[i] = std::move(aux[i]);
    for (int c = 0; c < R; ++c) {
        int lo = l + start[c + 1];
        int hi = l + start[c + 2] - 1;
        if (lo < hi) msdRadixSort(a, aux, lo, hi, d + 1);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> a(n), aux(n);
    for (string& s : a) cin >> s;
    if (!a.empty()) msdRadixSort(a, aux, 0, n - 1, 0);
    for (const string& s : a) cout << s << '\n';
}
