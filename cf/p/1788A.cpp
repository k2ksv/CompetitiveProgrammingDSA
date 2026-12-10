/**
*    a LGM is just a NEWBIE who kept trying
*                author: K2
*        created: 18.06.2026 17:16:19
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

// 4-Directional movement (Up, Right, Down, Left)
const int dx[4] = {-1, 0, 1, 0};
const int dy[4] = {0, 1, 0, -1};

// 8-Directional movement (Including diagonals)
const int ddx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int ddy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

/*
int x = INT_MIN    //Smallest Possible INTEGER
int x = INT_MAX    //Largest Possible INTEGER
*/

void Solve() { 
    int n; cin >> n;

    vector<long long> a(n);
    long long maxVal = 1;
    for (long long& x : a) {
        cin >> x;
        if (x > maxVal) {
            maxVal = x;
        }
    }

    int limit = static_cast<int>(min<long long>(maxVal, 10000000LL));
    vector<int> spf(limit + 1);
    iota(spf.begin(), spf.end(), 0);
    for (int i = 2; 1LL * i * i <= limit; i++) {
        if (spf[i] == i) {
            for (int j = i * i; j <= limit; j += i) {
                if (spf[j] == j) {
                    spf[j] = i;
                }
            }
        }
    }

    auto factorize = [&](long long x) {
        vector<pair<long long, int>> factors;
        if (x <= 1) {
            return factors;
        }
        if (x <= limit) {
            int cur = static_cast<int>(x);
            while (cur > 1) {
                int p = spf[cur];
                int cnt = 0;
                while (cur % p == 0) {
                    cur /= p;
                    cnt++;
                }
                factors.push_back({p, cnt});
            }
        } else {
            for (long long d = 2; d * d <= x; d++) {
                if (x % d == 0) {
                    int cnt = 0;
                    while (x % d == 0) {
                        x /= d;
                        cnt++;
                    }
                    factors.push_back({d, cnt});
                }
            }
            if (x > 1) {
                factors.push_back({x, 1});
            }
        }
        return factors;
    };

    unordered_map<long long, int> totalExp;
    for (long long x : a) {
        for (const auto& [p, cnt] : factorize(x)) {
            totalExp[p] += cnt;
        }
    }

    for (const auto& [p, totalCnt] : totalExp) {
        if (totalCnt % 2 != 0) {
            cout << -1 << "\n";
            return;
        }
    }

    int totalDistinctPrimes = static_cast<int>(totalExp.size());
    if (totalDistinctPrimes == 0) {
        cout << (n >= 2 ? 1 : -1) << "\n";
        return;
    }

    unordered_map<long long, int> prefExp;
    int matchedPrimes = 0;

    for (int i = 0; i < n - 1; i++) {
        bool exceededAny = false;

        for (const auto& [p, cnt] : factorize(a[i])) {
            int half = totalExp[p] / 2;
            int prevCnt = prefExp[p];
            int nextCnt = prevCnt + cnt;
            prefExp[p] = nextCnt;

            if (nextCnt > half) {
                exceededAny = true;
                break;
            }

            bool wasMatched = (prevCnt == half);
            bool nowMatched = (nextCnt == half);

            if (!wasMatched && nowMatched) {
                matchedPrimes++;
            } else if (wasMatched && !nowMatched) {
                matchedPrimes--;
            }
        }

        if (exceededAny) {
            break;
        }

        if (matchedPrimes == totalDistinctPrimes) {
            cout << i + 1 << "\n";
            return;
        }
    }

    cout << -1 << "\n";
}
// void Solve() {
//     int n;
//     cin>>n;
//     int sum = 0;
//     int a[n];
//     for (int i=0; i<n; i++){
//         cin>>a[i];
//         sum += a[i] == 2;
//     }
//     int s = 0;
//     for (int i=0; i<n-1; i++){
//         s += a[i] == 2;
//         if (s==sum - s){
//             cout<<i+1<<"\n";
//             return;
//         }
//     }
//     cout<<-1<<"\n";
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
DON'T GET STUCK ON SINGLE APPROACH
JSUT TRY
*/