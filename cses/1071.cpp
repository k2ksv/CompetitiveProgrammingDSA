/**
 *    a LGM is just a NEWBIE who kept trying
 *                author: K2
 *        created: 03.12.2026 15:51:14
 **/

#include <bits/stdc++.h>
using namespace std;

//#define int long long
using ll  = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi  = vector<int>;
using vll = vector<ll>;
#define f first
#define s second
#define pb push_back
#define all(x) begin(x), end(x)
#define sz(x) static_cast<int>((x).size())

/* debug */
#ifdef LOCAL
  #define dbg(x) cerr << #x << " = " << (x) << '\n'
  #define dbg2(x,y) cerr << #x << "=" << (x) << " " << #y << "=" << (y) << '\n'
#else
  #define dbg(x)
  #define dbg2(x,y)
#endif

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll randint(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

constexpr ll  INF = 4e18;
constexpr int MOD = 1e9 + 7;

template<class T> bool chmin(T& a, const T& b) { return b < a ? (a = b, true) : false; }
template<class T> bool chmax(T& a, const T& b) { return a < b ? (a = b, true) : false; }

// 1-indexed concentric ring value for (i, j) in an n x n grid (0 <= i, j < n)
inline int ring_score(int i, int j, int n = 10) {
    return min({i + 1, n - i, j + 1, n - j});
}

// Standard 4-directional movement (Up, Down, Left, Right)
// constexpr int dx[4] = {-1, 1, 0, 0};
// constexpr int dy[4] = {0, 0, -1, 1};

// 8-Directional movement (surrounding cells)
// constexpr int ddx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
// constexpr int ddy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

/*
LIMITS:
- int  : [-2e9, 2e9]   (INT_MIN / INT_MAX)
- ll   : [-9e18, 9e18] (LLONG_MIN / LLONG_MAX)

QUICK TRICKS:
- __lg(x)                 : floor(log2(x)) in O(1) for x > 0
- __builtin_popcountll(x) : set bits in 64-bit x
- __builtin_ctzll(x)      : trailing zeros in 64-bit x (x > 0)
- (1LL << i)              : 2^i safely in 64-bit
- (a + b - 1) / b         : ceil(a / b) for a >= 0, b > 0
- 1LL * n * (n + 1) / 2   : cast to ll BEFORE multiplying
- ring_score(i, j, n)     : 1-indexed border distance in n x n grid
- sort(all(v)); v.erase(unique(all(v)), v.end()); : deduplicate / compress
- return void(cout << "NO\n"); : one-liner early exit in void Solve()

COMMON MISTAKES:
- accumulate(all(v), 0)   -> sums in 32-bit int! Always pass 0LL
- v.size() - 1 when empty -> unsigned underflow! Use sz(v)
- mp[x] just to check key -> inserts {x, 0}! Use mp.count(x) / mp.find(x)
- unordered_map / set     -> anti-hash TLE risk; prefer map or sorted vector
- multiset s.erase(val)   -> deletes ALL copies; use s.erase(s.find(val)) for one
- endl instead of '\n'   -> flushes every line; slows output
*/

void solve() {
    ll y, x;
    cin >> y >> x;

    if (x == y) {
        cout << x * x - x + 1 << "\n";
    } else if (x < y) {
        if (y % 2 == 1) {
            cout << (y - 1) * (y - 1) + x << "\n";
        } else {
            cout << y * y - x + 1 << "\n";
        }
    } else {
        if (x % 2 == 1) {
            cout << x * x - y + 1 << "\n";
        } else {
            cout << (x - 1) * (x - 1) + y << "\n";
        }
    }
}

//int32_t main() {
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
        solve();
    }

#ifdef LOCAL
    auto _t1 = chrono::high_resolution_clock::now();
    cerr << "\n[time] "
         << chrono::duration_cast<chrono::milliseconds>(_t1 - _t0).count()
         << " ms\n";
#endif

    return 0;
}

/*
ALWAYS TRY TO FIND MATHEMATICAL EQUATIONS
THINK DIFFERENTLY
DON'T GET STUCK ON SINGLE APPROACH
*/