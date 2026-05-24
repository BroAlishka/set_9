#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> a(n);
    for (string& s : a) cin >> s;
    if (!a.empty()) stringQuickSort(a, 0, n - 1, 0);
    for (const string& s : a) cout << s << '\n';
}
