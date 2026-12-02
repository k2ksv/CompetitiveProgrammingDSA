#include <bits/stdc++.h>
using namespace std;

using ll  = long long;

/* debug */
#ifdef LOCAL
  #define dbg(x) cerr << #x << " = " << (x) << '\n'
  #define dbg2(x,y) cerr << #x << "=" << (x) << " " << #y << "=" << (y) << '\n'
#else
  #define dbg(x)
  #define dbg2(x,y)
#endif

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
auto randint(ll l, ll r) { return uniform_int_distribution<ll>(l,r)(rng); }

const ll  INF = 2e18;
const int MOD = 1e9 + 7;

// void Solve() {
//     int n, k;
//     cin >> n >> k;
//     vector<int> a(n);
//     for (int i = 0; i < n; i++) {
//       cin >> a[i];
//     }
//     cout << (k > 1 || is_sorted(a.begin(), a.end()) ? "YES" : "NO") << '\n';
// }


void Solve(){
    int n, k; cin >> n >> k;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    cout << (k > 1 || is_sorted(a.begin(), a.end()) ? "YES" : "NO") << '\n';
}

// void Solve() {
//     int n, k;
//     cin >> n >> k;
//     vector<int> a(n);
//     for (auto& x : a) {
//         cin >> x;
//     }

//     if (k >= 2) {
//         cout << "YES\n";
//         return;
//     }

//     for (int i = 1; i < n; i++) {
//         if (a[i] < a[i - 1]) {
//             cout << "NO\n";
//             return;
//         }
//     }
//     cout << "YES\n";
// }


// bool isShorted(const vector<int>& a) {
//     for (int i = 1; i < (int)a.size(); i++) {
//         if (a[i] < a[i - 1]) return false;
//     }
//     return true;
// }

// void Solve() {
//     int n, k;
//     cin >> n >> k;
//     vector<int> a(n);
//     for (auto& x : a) {
//         cin >> x;
//     }

//     if (k >= 2 || isShorted(a)) {
//         cout << "YES\n";
//     } else {
//         cout << "NO\n";
//     }
// }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

#ifndef ONLINE_JUDGE
    (void)freopen("input.txt",  "r", stdin);
    (void)freopen("output.txt", "w", stdout);
#endif

#ifdef LOCAL
    auto _t0 = chrono::high_resolution_clock::now();
#endif

    int t = 1;
    cin >> t;
    while (t--) { 
        Solve();
    }

#ifdef LOCAL
    auto _t1 = chrono::high_resolution_clock::now();
    cerr << "\n[time] "
         << chrono::duration_cast<chrono::milliseconds>(_t1-_t0).count()
         << " ms\n";
#endif

    return 0;
}

/*
THINK DIFFERENTLY
*/