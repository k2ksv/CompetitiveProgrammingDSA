/**
 *     a GRANDMASTER is just a NEWBIE who kept trying
 *     author:  K2
 *     problem: 581D
 *     created: 14.12.2026 10:59:17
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

void solve() {
    int w[3], h[3];
    char id[3] = {'A', 'B', 'C'};
    int total_area = 0;

    for (int i = 0; i < 3; i++) {
        cin >> w[i] >> h[i];
        total_area += w[i] * h[i];
    }

    int n = round(sqrt(total_area));
    if (n * n != total_area) {
        cout << -1 << "\n";
        return;
    }

    for (int mask = 0; mask < 8; mask++) {
        int cw[3], ch[3];
        for (int i = 0; i < 3; i++) {
            cw[i] = w[i];
            ch[i] = h[i];
            if ((mask >> i) & 1) {
                swap(cw[i], ch[i]);
            }
        }

        if (cw[0] == n && cw[1] == n && cw[2] == n && ch[0] + ch[1] + ch[2] == n) {
            cout << n << "\n";
            for (int i = 0; i < 3; i++) {
                for (int row = 0; row < ch[i]; row++) {
                    cout << string(n, id[i]) << "\n";
                }
            }
            return;
        }

        for (int top = 0; top < 3; top++) {
            int b1 = (top + 1) % 3;
            int b2 = (top + 2) % 3;

            if (cw[top] == n && ch[b1] == ch[b2] && ch[top] + ch[b1] == n && cw[b1] + cw[b2] == n) {
                cout << n << "\n";
                for (int row = 0; row < ch[top]; row++) {
                    cout << string(n, id[top]) << "\n";
                }
                for (int row = 0; row < ch[b1]; row++) {
                    cout << string(cw[b1], id[b1]) << string(cw[b2], id[b2]) << "\n";
                }
                return;
            }
        }
    }

    cout << -1 << "\n";
}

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
    // cin >> tc;
    while (tc--) solve();

#ifdef LOCAL
    auto t1 = chrono::high_resolution_clock::now();
    cerr << "\n[time] " << chrono::duration_cast<chrono::milliseconds>(t1 - t0).count() << " ms\n";
#endif

    return 0;    //https://stackoverflow.com/questions/4138649/why-is-return-0-optional
}