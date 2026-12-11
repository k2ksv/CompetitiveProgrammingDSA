#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    auto randint = [&](long long l, long long r) {
        return uniform_int_distribution<long long>(l, r)(rng);
    };

    int t = 20;
    cout << t << '\n';
    for (int i = 0; i < t; i++) {
        int n = (int)randint(1, 10);
        int k = (int)randint(1, n);
        long long maxSum = 1LL * n * (n + 1) / 2;
        long long x = randint(1, maxSum + 3);
        cout << n << ' ' << k << ' ' << x << '\n';
    }
    return 0;
}