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
//     int n; cin >> n;
//     string s; cin >> s;
//     int curr = 0;
//     int mx = 0;
//     int ok = 0;
//     for (auto x : s){
//         if (x == '#'){
//             mx = max(mx, curr);
//             curr = 0;
//         } else {
//             curr++;
//             ok++;
//         }
//     }
//     mx = max(mx, curr);
//     if (mx > 2) cout << 2 << "\n";
//     else cout << ok << "\n";
// }

void Solve(){
    int n; cin >> n;
    string s; cin >> s;
    int mx = 0; int cur = 0; int total = 0;
    for (auto x : s){
        if (x == '#'){
            mx = max(mx, cur);
            cur = 0;
        }else{
            cur++; total++;
        }    
        
    }
    mx = max(mx, cur);
    if(mx>2){
        cout << 2 << "\n";
    }else{
        cout << total << "\n";
    }
}
// if its not allow to shift water beyond # or wall
// void Solve() {
//     int n; cin >> n;
//     string s; cin >> s;
//     int ans = 0, cur = 0;
//     for (char x : s) {
//         if (x == '#') {
//             ans += min(cur, 2);
//             cur = 0;
//         } else {
//             cur++;
//         }
//     }
//     ans += min(cur, 2);
//     cout << ans << "\n";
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