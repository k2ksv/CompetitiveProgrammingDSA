#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n, k;
        long long x;
        cin >> n >> k >> x;

        bool ok = false;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (__builtin_popcount((unsigned)mask) != k) continue;
            long long sum = 0;
            for (int i = 0; i < n; i++) {
                if ((mask >> i) & 1) sum += (i + 1);
            }
            if (sum == x) {
                ok = true;
                break;
            }
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}