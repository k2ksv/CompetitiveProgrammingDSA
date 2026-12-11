/**
*    a LGM is just a NEWBIE who kept trying
*                author: K2
*        created: 19.06.2026 19:30:36
**/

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

// Standard 4-directional movement (Up, Down, Left, Right)
// int dx[] = {-1, 1, 0, 0};
// int dy[] = {0, 0, -1, 1};

// 8-Directional movement (King's moves / surrounding cells)
// int ddx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
// int ddy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

/*
int x = INT_MIN    //Smallest Possible INTEGER
int x = INT_MAX    //Largest Possible INTEGER
*/

void Solve() {
    int n, k; cin >> n >> k;
    string s; cin >> s;

    map<char, int> mp;
    for(int i = 0; i < n; i++) {
        mp[s[i]]++;
    }
    int oc = 0;
    for (auto it = mp.begin(); it != mp.end(); it++) {
        if (it->second & 1) {
            oc++;
        }
    }
    if(oc > k + 1) {
        cout << "NO\n";
    }
    else cout << "YES\n";
}

// void Solve() {
//     int n, k;
//     cin >> n >> k;
    
//     string s;
//     cin >> s;
//     vector<int> freq(26, 0);
//     for (char c : s) {
//         freq[c - 'a']++;
//     }
    
//     int odd_count = 0;
//     for (int i = 0; i < 26; i++) {
//         if (freq[i] % 2 != 0) {
//             odd_count++;
//         }
//     }
//     if (k >= odd_count - 1) {
//         cout << "YES\n";
//     } else {
//         cout << "NO\n";
//     }

    // int N, K; cin >> N >> K;
	// std::array<int, 26> cnt; cnt.fill(0);
	// std::string s; cin >> s;
	// for (char c : s) cnt[c - 'a'] ^= 1;
	// int num_odd = 0;
	// for (int a : cnt) num_odd += a;
	// cout << (K < num_odd - 1 ? "NO" : "YES") << '\n';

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
DON'T GET STUCK ON SINGLE APPROACH
JSUT TRY
*/