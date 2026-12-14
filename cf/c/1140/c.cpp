/**
 *    a LGM is just a NEWBIE who kept trying
 *    author:  K2
 *    problem: c
 *    created: 11.12.2026 20:31:37
 **/

#pragma GCC diagnostic ignored "-Wunknown-pragmas"
#ifndef LOCAL
#pragma GCC optimize("O3,unroll-loops")
#endif
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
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

#pragma region debug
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
#pragma endregion

#pragma region helpers
template <class T> istream& operator>>(istream& is, vector<T>& v) { for (auto& x : v) is >> x; return is; }
template <class A, class B> istream& operator>>(istream& is, pair<A, B>& p) { return is >> p.first >> p.second; }
template <class T> void pv(const vector<T>& v, char sep = ' ') { if (v.empty()) { cout << '\n'; return; } for (int idx = 0; idx < sz(v); idx++) cout << v[idx] << (idx + 1 < sz(v) ? sep : '\n'); }
inline void YN(bool cond) { cout << (cond ? "YES\n" : "NO\n"); }

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll randInt(ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); }

constexpr ll  INF  = 4e18;
constexpr int IINF = 1e9;
constexpr int MOD  = 1e9 + 7;
constexpr ld  PI   = 3.14159265358979323846L;
constexpr ld  EPS  = 1e-9L;

template <class T> bool chmin(T& lhs, const T& rhs) { return rhs < lhs ? (lhs = rhs, true) : false; }
template <class T> bool chmax(T& lhs, const T& rhs) { return lhs < rhs ? (lhs = rhs, true) : false; }

constexpr int dx[4]  = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
constexpr int ddx[8] = {-1, -1, -1, 0, 0, 1, 1, 1}, ddy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

struct chash {
    static ull splitmix64(ull x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(ull x) const {
        static const ull R = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + R);
    }
};

template <class T> using ordset = __gnu_pbds::tree<T, __gnu_pbds::null_type, less<T>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;
#pragma endregion

#pragma region math
ll power(ll base, ll exp, ll mod = MOD) {
    ll res = 1; base %= mod;
    for (; exp; exp >>= 1, base = base * base % mod) if (exp & 1) res = res * base % mod;
    return res;
}

template <int M> struct Mint {
    int v;
    Mint(ll x = 0) : v(int((x % M + M) % M)) {}
    Mint operator-() const { return Mint(v ? M - v : 0); }
    Mint& operator+=(Mint o) { if ((v += o.v) >= M) v -= M; return *this; }
    Mint& operator-=(Mint o) { if ((v -= o.v) < 0) v += M; return *this; }
    Mint& operator*=(Mint o) { v = int(1LL * v * o.v % M); return *this; }
    Mint& operator/=(Mint o) { return *this *= o.inv(); }
    Mint pow(ll exp) const { Mint r = 1, a = *this; for (; exp; exp >>= 1, a *= a) if (exp & 1) r *= a; return r; }
    Mint inv() const { return pow(M - 2); }
    bool operator==(const Mint& o) const = default;
    friend Mint operator+(Mint a, Mint b) { return a += b; }
    friend Mint operator-(Mint a, Mint b) { return a -= b; }
    friend Mint operator*(Mint a, Mint b) { return a *= b; }
    friend Mint operator/(Mint a, Mint b) { return a /= b; }
    friend istream& operator>>(istream& is, Mint& a) { ll x; is >> x; a = Mint(x); return is; }
    friend ostream& operator<<(ostream& os, Mint a) { return os << a.v; }
};
using mint = Mint<MOD>;

struct Comb {
    vector<mint> fct, ifct;
    Comb(int maxN) : fct(maxN + 1), ifct(maxN + 1) {
        fct[0] = 1;
        for (int idx = 1; idx <= maxN; idx++) fct[idx] = fct[idx - 1] * idx;
        ifct[maxN] = fct[maxN].inv();
        for (int idx = maxN; idx > 0; idx--) ifct[idx - 1] = ifct[idx] * idx;
    }
    mint C(int nVal, int kVal) const { return (kVal < 0 || kVal > nVal) ? mint(0) : fct[nVal] * ifct[kVal] * ifct[nVal - kVal]; }
    mint P(int nVal, int kVal) const { return (kVal < 0 || kVal > nVal) ? mint(0) : fct[nVal] * ifct[nVal - kVal]; }
};

vi spf, primes;
void sieve(int lim) {
    spf.assign(lim + 1, 0);
    primes.clear();
    for (int idx = 2; idx <= lim; idx++) {
        if (!spf[idx]) spf[idx] = idx, primes.pb(idx);
        for (int pr : primes) {
            if (pr > spf[idx] || 1LL * idx * pr > lim) break;
            spf[idx * pr] = pr;
        }
    }
}

#ifdef __SIZEOF_INT128__
using i128 = __int128;
ull mulMod(ull a, ull b, ull mod) { return (unsigned __int128)a * b % mod; }
ostream& operator<<(ostream& os, i128 x) {
    if (x == 0) return os << '0';
    if (x < 0) { os << '-'; x = -x; }
    string str;
    for (; x > 0; x /= 10) str += char('0' + int(x % 10));
    reverse(all(str));
    return os << str;
}
#else
ull mulMod(ull a, ull b, ull mod) { ull q = (ld)a * b / mod; ll r = (ll)(a * b - q * mod) % (ll)mod; return r < 0 ? r + mod : r; }
#endif
ull powMod(ull a, ull exp, ull mod) { ull r = 1; for (a %= mod; exp; exp >>= 1, a = mulMod(a, a, mod)) if (exp & 1) r = mulMod(r, a, mod); return r; }
bool isPrime(ull num) {
    if (num < 2) return false;
    for (ull pr : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) if (num % pr == 0) return num == pr;
    ull rem = num - 1; int sft = 0;
    while ((rem & 1) == 0) rem >>= 1, sft++;
    for (ull base : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        ull cur = powMod(base, rem, num);
        if (cur == 1 || cur == num - 1) continue;
        bool comp = true;
        for (int idx = 1; idx < sft && comp; idx++) { cur = mulMod(cur, cur, num); if (cur == num - 1) comp = false; }
        if (comp) return false;
    }
    return true;
}
#pragma endregion

#pragma region data_structures
struct DSU {
    vi par, siz;
    DSU(int szN) : par(szN), siz(szN, 1) { iota(all(par), 0); }
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (siz[a] < siz[b]) swap(a, b);
        par[b] = a; siz[a] += siz[b];
        return true;
    }
};

template <class T> struct BIT {
    int szN; vector<T> bit;
    BIT(int n_) : szN(n_), bit(n_ + 1, T(0)) {}
    void add(int idx, T val) { for (idx++; idx <= szN; idx += idx & -idx) bit[idx] += val; }
    T sum(int idx) const { T res = 0; for (idx++; idx > 0; idx -= idx & -idx) res += bit[idx]; return res; }
    T sum(int lo, int hi) const { return sum(hi) - (lo ? sum(lo - 1) : T(0)); }
    int lowerBound(T target) const {
        int pos = 0;
        for (int pw = 1 << __lg(max(1, szN)); pw; pw >>= 1)
            if (pos + pw <= szN && bit[pos + pw] < target) { pos += pw; target -= bit[pos]; }
        return pos;
    }
};

template <class T, class Op> struct SegTree {
    int szN; T id; Op op; vector<T> seg;
    SegTree(int n_, T id_, Op op_) : szN(n_), id(id_), op(op_), seg(2 * n_, id_) {}
    void build(const vector<T>& arr) {
        for (int idx = 0; idx < szN; idx++) seg[szN + idx] = arr[idx];
        for (int idx = szN - 1; idx > 0; idx--) seg[idx] = op(seg[2 * idx], seg[2 * idx + 1]);
    }
    void set(int idx, T val) { for (seg[idx += szN] = val; idx >>= 1; ) seg[idx] = op(seg[2 * idx], seg[2 * idx + 1]); }
    T query(int lo, int hi) const {
        T accL = id, accR = id;
        for (lo += szN, hi += szN; lo < hi; lo >>= 1, hi >>= 1) {
            if (lo & 1) accL = op(accL, seg[lo++]);
            if (hi & 1) accR = op(seg[--hi], accR);
        }
        return op(accL, accR);
    }
};

template <class T, class Op> struct Sparse {
    vector<vector<T>> sp; Op op;
    Sparse(const vector<T>& arr, Op op_) : sp(1, arr), op(op_) {
        for (int lvl = 1; (1 << lvl) <= sz(arr); lvl++) {
            sp.emplace_back(sz(arr) - (1 << lvl) + 1);
            for (int idx = 0; idx + (1 << lvl) <= sz(arr); idx++)
                sp[lvl][idx] = op(sp[lvl - 1][idx], sp[lvl - 1][idx + (1 << (lvl - 1))]);
        }
    }
    T query(int lo, int hi) const { assert(lo < hi); int lvl = __lg(hi - lo); return op(sp[lvl][lo], sp[lvl][hi - (1 << lvl)]); }
};
#pragma endregion

#pragma region graphs_and_strings
vll dijkstra(const vector<vector<pair<int, ll>>>& adj, int src) {
    vll dist(sz(adj), INF);
    priority_queue<pll, vector<pll>, greater<>> pq;
    dist[src] = 0; pq.push({0, src});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du > dist[u]) continue;
        for (auto [v, w] : adj[u]) if (chmin(dist[v], du + w)) pq.push({dist[v], v});
    }
    return dist;
}

vi zFunc(const string& str) {
    int len = sz(str); vi z(len);
    for (int idx = 1, lo = 0, hi = 0; idx < len; idx++) {
        if (idx < hi) z[idx] = min(hi - idx, z[idx - lo]);
        while (idx + z[idx] < len && str[z[idx]] == str[idx + z[idx]]) z[idx]++;
        if (idx + z[idx] > hi) lo = idx, hi = idx + z[idx];
    }
    return z;
}

vi pFunc(const string& str) {
    int len = sz(str); vi pi(len);
    for (int idx = 1; idx < len; idx++) {
        int prev = pi[idx - 1];
        while (prev && str[idx] != str[prev]) prev = pi[prev - 1];
        if (str[idx] == str[prev]) prev++;
        pi[idx] = prev;
    }
    return pi;
}
#pragma endregion


void solve() {
    ll n, x; cin >> n >> x;
    vector<ll> a(n);
    for(auto &v : a) cin >> v;
    string ans;
    ll mn = 0;
    for (int i = 0; i < n; i++) {
        pair<ll, char> opr[3] = {{a[i], '-'},{a[i] + x, '+'},{a[i] * x, '*'}};
        sort(opr, opr + 3);
        bool found = false;
        for (auto [val, op] : opr) {
            if (val >= mn) {
                mn = val;
                ans += op;
                found = true;
                break;
            }
        }
        if (!found) {
            cout << -1 << '\n';
            return;
        }
    }
    cout << ans << '\n';
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(10);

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

    return 0;
}