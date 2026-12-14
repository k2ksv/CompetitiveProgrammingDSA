/**
*    a LGM is just a NEWBIE who kept trying
*                author: K2
*        created: 05.07.2026 19:40:36
**/

#include <bits/stdc++.h>
using namespace std;

//#define int long long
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

int n, q;
const int N = 2e5 + 7;

int a[N], p[N];
 
void Solve() 
{
    cin >> n>> q;
    
    for (int i=1; i<=n; i++){
        cin>>a[i];
        p[i] = p[i-1] + a[i];
    }
    
    for (int i=1; i<=q; i++){
        int l, r, k;
        cin >> l >> r >> k;
        
        int sum = (r-l+1) * k + p[l-1] + p[n] - p[r];
        cout << ((sum & 1) ? "YES" : "NO") << "\n";
    }
    
}

// void Solve() {
//     int n; int q; cin >> n; cin >> q;

//     vector<ll> arr(n+1, 0);
//     vector<ll> pref(n+1, 0);

//     for(int i = 1; i <= n; i++) {
//         cin >> arr[i];
//         pref[i] = pref[i-1] + arr[i];
//     }
//     ll prefSum = pref[n];

//     while(q--) {
//         ll l, r, k; cin >> l >> r >> k;

//         ll oldSum = pref[r] - pref[l-1];
//         ll e = (r - l + 1);
//         ll newSum = e * k;

//         ll newTotalSum = prefSum - oldSum + newSum;

//         cout << (newTotalSum % 2 != 0 ? "YES" : "NO") << '\n';
//     }
// }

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
ALWAYS TRY TO FIND MATHEMATICAL EQUATIONS
THINK DIFFERENTLY
DON'T GET STUCK ON SINGLE APPROACH
*/