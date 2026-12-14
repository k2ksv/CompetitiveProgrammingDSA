/**
 *     a GRANDMASTER is just a NEWBIE who kept trying
 *     author:  K2
 *     problem: a
 *     created: 13.12.2026 13:40:20
 **/

#include <bits/stdc++.h>
using namespace std;

using ll  = long long;
using ull = unsigned long long;
using ld  = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi  = vector<int>;
using vll = vector<ll>;

#define pb push_back
#define all(x) begin(x), end(x)
#define sz(x) static_cast<int>((x).size())
#define rep(i, a, b) for (int i = (a); i < (b); i++)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); i--)

#ifdef LOCAL
  template <class T> concept Rng = requires(T t) { begin(t); end(t); } && !is_convertible_v<T, string_view>;
  template <class A, class B> ostream& operator<<(ostream& o, const pair<A, B>& p);
  template <class... A> ostream& operator<<(ostream& o, const tuple<A...>& t);
  template <Rng T> ostream& operator<<(ostream& o, const T& c);
  template <class A, class B> ostream& operator<<(ostream& o, const pair<A, B>& p) { return o << '(' << p.first << ", " << p.second << ')'; }
  template <class... A> ostream& operator<<(ostream& o, const tuple<A...>& t) {
      o << '('; apply([&](const auto&... x) { int sep = 0; ((o << (sep++ ? ", " : "") << x), ...); }, t); return o << ')';
  }
  template <Rng T> ostream& operator<<(ostream& o, const T& c) { o << '{'; int sep = 0; for (const auto& x : c) { if (sep++) o << ", "; o << x; } return o << '}'; }
  template <class T, class C> ostream& operator<<(ostream& o, queue<T, C> q) { vector<T> v; for (; !q.empty(); q.pop()) v.push_back(q.front()); return o << v; }
  template <class T, class C> ostream& operator<<(ostream& o, stack<T, C> q) { vector<T> v; for (; !q.empty(); q.pop()) v.push_back(q.top()); return o << v; }
  template <class T, class C, class P> ostream& operator<<(ostream& o, priority_queue<T, C, P> q) { vector<T> v; for (; !q.empty(); q.pop()) v.push_back(q.top()); return o << v; }
  inline vector<string> dbgSplit(const string& str) {
      vector<string> res; string cur; int depth = 0; bool inQuotes = false;
      for (char ch : str) {
          if (ch == '"') inQuotes = !inQuotes;
          if (!inQuotes && (ch == '(' || ch == '[' || ch == '{')) depth++;
          if (!inQuotes && (ch == ')' || ch == ']' || ch == '}')) depth--;
          if (ch == ',' && depth == 0 && !inQuotes) { res.push_back(cur); cur.clear(); }
          else if (!(ch == ' ' && cur.empty())) cur += ch;
      }
      res.push_back(cur); return res;
  }
  template <class... A> void dbgImpl(int line, const string& names, const A&... args) {
      auto nm = dbgSplit(names); int idx = 0;
      cerr << "[L" << line << "] ";
      ((cerr << (idx ? ",  " : "") << nm[idx] << " = " << args, idx++), ...);
      cerr << '\n';
  }
  #define dbg(...) dbgImpl(__LINE__, #__VA_ARGS__, __VA_ARGS__)
#else
  #define dbg(...)
#endif

template <class T> istream& operator>>(istream& is, vector<T>& v) { for (auto& x : v) is >> x; return is; }
template <class A, class B> istream& operator>>(istream& is, pair<A, B>& p) { return is >> p.first >> p.second; }
template <class T> void pv(const vector<T>& v, char sep = ' ') { rep(i, 0, sz(v)) cout << v[i] << (i + 1 < sz(v) ? sep : '\n'); if (v.empty()) cout << '\n'; }
inline void YN(bool cond) { cout << (cond ? "YES\n" : "NO\n"); }

template <class T> bool chmin(T& a, const T& b) { return b < a ? (a = b, true) : false; }
template <class T> bool chmax(T& a, const T& b) { return a < b ? (a = b, true) : false; }
template <class T> void compress(vector<T>& v) { sort(all(v)); v.erase(unique(all(v)), end(v)); }

ll floorDiv(ll a, ll b) { return a / b - ((a ^ b) < 0 && a % b); }
ll ceilDiv(ll a, ll b)  { return a / b + ((a ^ b) > 0 && a % b); }
bool inGrid(int r, int c, int H, int W) { return 0 <= r && r < H && 0 <= c && c < W; }

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll randInt(ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); }

constexpr ll  INF  = 4e18;
constexpr int IINF = 0x3f3f3f3f;
constexpr int MOD  = 1e9 + 7;
constexpr ld  PI   = 3.14159265358979323846L;
constexpr ld  EPS  = 1e-9L;

constexpr int dx[4]  = {-1, 1, 0, 0};
constexpr int dy[4] = {0, 0, -1, 1};
constexpr int ddx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
constexpr int ddy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};



void solve () {
    int n; cin >> n;
    string s, a, b; cin >> s >> a >> b;
    auto f = [&](string a){
        int h = 0;
        int ans = 0;
        for (int i = 0; i < n; i++){
            if (i > 0) h ^= (s[i - 1] == 'S');
            ans += h ^ (a[i] == '1');
        }
        return ans;
    };
    
    if (f(a) == f(b)){
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
}

// void solve() {
//     int n; cin >> n;
//     string s; cin >> s;
//     string a, b; cin >> a >> b;

//     if(a == b) {
//         cout << "YES" << "\n"; return; 
//     }

//     int cnt1 = count(a.begin(), a.end(), '1');
//     int cnt2 = count(b.begin(), b.end(), '1');
//     if (cnt1 % 2 != cnt2 % 2) {
//         cout << "NO\n";
//         return;
//     }

//     bool flagA = false, flagB = false;
//     for (int i = 0; i < n - 1; i++) {
//         if ((s[i] == 'S') == (a[i] == a[i + 1])) flagA = true;
//         if ((s[i] == 'S') == (b[i] == b[i + 1])) flagB = true;
//     }

//     cout << (flagA && flagB ? "YES\n" : "NO\n");

// }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

#if defined(LOCAL) && !defined(ONLINE_JUDGE)
    (void)freopen("input.txt",  "r", stdin);
    (void)freopen("output.txt", "w", stdout);
#endif

#ifdef LOCAL
    auto t0 = chrono::high_resolution_clock::now();
#endif

    int tc = 1;
    cin >> tc;
    while (tc--) solve();

#ifdef LOCAL
    auto t1 = chrono::high_resolution_clock::now();
    cerr << "\n[time] " << chrono::duration_cast<chrono::milliseconds>(t1 - t0).count() << " ms\n";
#endif

    return 0;    //https://stackoverflow.com/questions/4138649/why-is-return-0-optional
}