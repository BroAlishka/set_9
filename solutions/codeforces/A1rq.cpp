#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int R = 256;
const int ALPHABET = 75;

int charAt(const string& s, int d) {
    return d < (int)s.size() ? (unsigned char)s[d] : -1;
}

void stringQuickSort(vector<string>& a, int l, int r, int d) {
    if (r <= l) return;
    int m = l + (r - l) / 2;
    swap(a[l], a[m]);
    int lt = l, gt = r;
    int v = charAt(a[l], d);
    int i = l + 1;
    while (i <= gt) {
        int t = charAt(a[i], d);
        if (t < v) swap(a[lt++], a[i++]);
        else if (t > v) swap(a[i], a[gt--]);
        else ++i;
    }
    stringQuickSort(a, l, lt - 1, d);
    if (v >= 0) stringQuickSort(a, lt, gt, d + 1);
    stringQuickSort(a, gt + 1, r, d);
}

void msdRadixQuickSort(vector<string>& a, vector<string>& aux, int l, int r, int d) {
    if (r <= l) return;
    if (r - l + 1 < ALPHABET) {
        stringQuickSort(a, l, r, d);
        return;
    }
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
        if (lo < hi) msdRadixQuickSort(a, aux, lo, hi, d + 1);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> a(n), aux(n);
    for (string& s : a) cin >> s;
    if (!a.empty()) msdRadixQuickSort(a, aux, 0, n - 1, 0);
    for (const string& s : a) cout << s << '\n';
}
