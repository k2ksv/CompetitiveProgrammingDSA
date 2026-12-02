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
//     int n;
//     int x; 
//     cin >> n >> x;
//     int arr[n + 2]; 
//     arr[0] = 0;   
//     for(int i = 1; i <= n; i++){ 
//         cin >> arr[i];
//     }
//     arr[n + 1] = 2 * x - arr[n]; 
//     int ans = 0;
//     for(int i = 0; i <= n; i++){ 
//         ans = max(ans, arr[i + 1] - arr[i]); 
//     }
//     cout << ans << "\n";
// }



void Solve (){
    int n, x; cin >> n >> x;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    int ans = max(a[0], 2 * (x - a[n - 1]));
    for (int i = 1; i < n; i++) {
        ans = max(ans, a[i] - a[i - 1]);
    }
    cout << ans << "\n";
}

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