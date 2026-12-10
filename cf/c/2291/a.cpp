// K2
// Disclaimer: LLm is used;

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

using namespace std;

#ifdef __SIZEOF_INT128__
using int128 = __int128_t;
#else
using int128 = long long;
#endif

struct Agent {
    double Q;
    long long O, pIn, pOut;
    int l, r;
};

struct Fenwick {
    int n;
    vector<long long> bit;
    explicit Fenwick(int len = 0) : n(len), bit(len + 1, 0) {}
    void add(int idx, long long val) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += val;
    }
    long long query(int idx) const {
        long long s = 0;
        for (; idx > 0; idx -= idx & -idx) s += bit[idx];
        return s;
    }
    long long rangeQuery(int l, int r) const {
        if (l > r) return 0;
        return query(r) - query(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    auto startTime = chrono::steady_clock::now();

    int N, M;
    long long L0, B;
    if (!(cin >> N >> L0 >> B)) return 0;

    vector<Agent> agents(N + 1);
    double sumQ = 0.0;
    for (int i = 1; i <= N; ++i) {
        cin >> agents[i].Q >> agents[i].O >> agents[i].pIn >> agents[i].pOut;
        sumQ += agents[i].Q;
    }

    vector<vector<double>> S(N + 1, vector<double>(N + 1, 0.0));
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= N; ++j)
            cin >> S[i][j];

    vector<vector<double>> R(N + 1, vector<double>(N + 1, 0.0));
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= N; ++j)
            cin >> R[i][j];

    cin >> M;
    vector<vector<int>> adj(N + 1), revAdj(N + 1);
    vector<vector<uint8_t>> hasEdge(N + 1, vector<uint8_t>(N + 1, 0));
    vector<int> inDeg(N + 1, 0);

    for (int e = 0; e < M; ++e) {
        int u, v;
        cin >> u >> v;
        if (!hasEdge[u][v]) {
            hasEdge[u][v] = 1;
            adj[u].push_back(v);
            revAdj[v].push_back(u);
            inDeg[v]++;
        }
    }

    for (int i = 1; i <= N; ++i) {
        cin >> agents[i].l >> agents[i].r;
    }

    // 1. Tighten [l, r] windows along DAG
    vector<int> topo;
    topo.reserve(N);
    {
        vector<int> deg = inDeg;
        queue<int> q;
        for (int i = 1; i <= N; ++i)
            if (deg[i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            topo.push_back(u);
            for (int v : adj[u]) {
                agents[v].l = max(agents[v].l, agents[u].l + 1);
                if (--deg[v] == 0) q.push(v);
            }
        }
        for (int idx = N - 1; idx >= 0; --idx) {
            int u = topo[idx];
            for (int v : adj[u]) {
                agents[u].r = min(agents[u].r, agents[v].r - 1);
            }
        }
    }

    // 2. Construct initial permutation via EDF + Smith's rule tie-breaker (O / pIn)
    vector<int> pi(N + 1), pos(N + 1);
    {
        vector<int> deg = inDeg;
        vector<uint8_t> used(N + 1, 0);
        for (int k = 1; k <= N; ++k) {
            int best = -1;
            double bestRatio = 1e100;
            for (int i = 1; i <= N; ++i) {
                if (!used[i] && deg[i] == 0 && agents[i].l <= k) {
                    double ratio = (double)agents[i].O / (double)max(1LL, agents[i].pIn);
                    if (best == -1 || agents[i].r < agents[best].r ||
                        (agents[i].r == agents[best].r && ratio < bestRatio)) {
                        best = i;
                        bestRatio = ratio;
                    }
                }
            }
            if (best == -1) {
                for (int i = 1; i <= N; ++i) {
                    if (!used[i] && deg[i] == 0) {
                        if (best == -1 || agents[i].r < agents[best].r) best = i;
                    }
                }
            }
            pi[k] = best;
            pos[best] = k;
            used[best] = 1;
            for (int v : adj[best]) deg[v]--;
        }
    }

    Fenwick bitO(N), bitPin(N);
    auto rebuildState = [&](const vector<int>& perm, double& G, double& E, int128& cost, int& viols) {
        G = 0.0;
        E = 0.0;
        cost = 0;
        viols = 0;
        bitO = Fenwick(N);
        bitPin = Fenwick(N);
        long long T = L0;
        for (int k = 1; k <= N; ++k) {
            int u = perm[k];
            pos[u] = k;
            if (k < agents[u].l || k > agents[u].r) ++viols;
            bitO.add(k, agents[u].O);
            bitPin.add(k, agents[u].pIn);
            cost += (int128)agents[u].pIn * T + (int128)agents[u].pOut * agents[u].O;
            T += agents[u].O;
            if (k < N) {
                G += S[u][perm[k + 1]];
                E += R[u][perm[k + 1]];
            }
        }
    };

    double curG = 0.0, curE = 0.0;
    int128 curCost = 0;
    int curViols = 0;
    rebuildState(pi, curG, curE, curCost, curViols);

    const double invB = 1.0 / (double)B;
    auto evalObj = [&](double G, double E, int128 cost, int viols, double penaltyWeight) -> double {
        double val = (sumQ + G > 0.0 ? log(sumQ + G) : 0.0) - (double)cost * invB - 0.002 * E;
        if (cost > B) {
            val -= penaltyWeight * ((double)(cost - B) * invB);
        }
        if (viols > 0) {
            val -= 10.0 * (double)viols;
        }
        return val;
    };

    vector<int> bestPi = pi;
    double bestValidScore = -1e18;
    if (curViols == 0 && curCost <= B) {
        bestValidScore = evalObj(curG, curE, curCost, 0, 0.0);
    }

    auto maybeUpdateBest = [&]() {
        if (curViols == 0 && curCost <= B) {
            double sc = evalObj(curG, curE, curCost, 0, 0.0);
            if (sc > bestValidScore) {
                bestValidScore = sc;
                bestPi = pi;
            }
        }
    };

    mt19937_64 rng(42);
    auto nextDouble = [&]() -> double {
        return (rng() >> 11) * (1.0 / 9007199254740992.0);
    };

    // Helper to evaluate & apply a swap (a < b)
    auto trySwap = [&](int a, int b, double temp, double penaltyW, bool greedyOnly) -> bool {
        if (a >= b || a < 1 || b > N) return false;
        int u = pi[a], v = pi[b];

        if (b == a + 1) {
            if (hasEdge[u][v]) return false;
        } else {
            for (int pred : revAdj[v]) if (pos[pred] >= a) return false;
            for (int succ : adj[v]) if (pos[succ] <= a) return false;
            for (int pred : revAdj[u]) if (pos[pred] >= b) return false;
            for (int succ : adj[u]) if (pos[succ] <= b) return false;
        }

        int oldViols = ((a < agents[u].l || a > agents[u].r) ? 1 : 0) +
                       ((b < agents[v].l || b > agents[v].r) ? 1 : 0);
        int newViols = ((b < agents[u].l || b > agents[u].r) ? 1 : 0) +
                       ((a < agents[v].l || a > agents[v].r) ? 1 : 0);
        int dViols = newViols - oldViols;

        double dG = 0.0, dE = 0.0;
        if (b == a + 1) {
            if (a > 1) {
                dG += S[pi[a - 1]][v] - S[pi[a - 1]][u];
                dE += R[pi[a - 1]][v] - R[pi[a - 1]][u];
            }
            dG += S[v][u] - S[u][v];
            dE += R[v][u] - R[u][v];
            if (b < N) {
                dG += S[u][pi[b + 1]] - S[v][pi[b + 1]];
                dE += R[u][pi[b + 1]] - R[v][pi[b + 1]];
            }
        } else {
            if (a > 1) {
                dG += S[pi[a - 1]][v] - S[pi[a - 1]][u];
                dE += R[pi[a - 1]][v] - R[pi[a - 1]][u];
            }
            dG += S[v][pi[a + 1]] - S[u][pi[a + 1]];
            dE += R[v][pi[a + 1]] - R[u][pi[a + 1]];
            dG += S[pi[b - 1]][u] - S[pi[b - 1]][v];
            dE += R[pi[b - 1]][u] - R[pi[b - 1]][v];
            if (b < N) {
                dG += S[u][pi[b + 1]] - S[v][pi[b + 1]];
                dE += R[u][pi[b + 1]] - R[v][pi[b + 1]];
            }
        }

        long long dO = agents[v].O - agents[u].O;
        long long prefTa = L0 + bitO.query(a - 1);
        long long prefTb = (b == a + 1) ? (prefTa + agents[u].O) : (L0 + bitO.query(b - 1));
        long long midPin = (b == a + 1) ? 0LL : bitPin.rangeQuery(a + 1, b - 1);

        int128 dCost = (int128)(agents[v].pIn - agents[u].pIn) * prefTa
                     + (int128)midPin * dO
                     + (int128)agents[u].pIn * (prefTb + dO)
                     - (int128)agents[v].pIn * prefTb;

        double curEval = evalObj(curG, curE, curCost, curViols, penaltyW);
        double newEval = evalObj(curG + dG, curE + dE, curCost + dCost, curViols + dViols, penaltyW);
        double diff = newEval - curEval;

        bool accept = greedyOnly ? (diff > 1e-12)
                                 : (diff >= 0.0 || (temp > 1e-12 && diff > -10.0 * temp && nextDouble() < exp(diff / temp)));
        if (!accept) return false;

        swap(pi[a], pi[b]);
        pos[u] = b;
        pos[v] = a;
        bitO.add(a, dO);
        bitO.add(b, -dO);
        long long dPin = agents[v].pIn - agents[u].pIn;
        bitPin.add(a, dPin);
        bitPin.add(b, -dPin);

        curG += dG;
        curE += dE;
        curCost += dCost;
        curViols += dViols;
        maybeUpdateBest();
        return true;
    };

    // Helper to evaluate & apply single-element shift (move pi[a] -> b)
    auto tryShift = [&](int a, int b, double temp, double penaltyW, bool greedyOnly) -> bool {
        if (a == b || a < 1 || b < 1 || a > N || b > N) return false;
        int u = pi[a];
        if (b < agents[u].l || b > agents[u].r) return false;

        int dViols = 0;
        if (a < b) {
            for (int succ : adj[u]) {
                if (pos[succ] <= b) return false;
            }
            for (int k = a + 1; k <= b; ++k) {
                if (k - 1 < agents[pi[k]].l) return false;
            }
            if (a < agents[u].l || a > agents[u].r) --dViols;
            if (b < agents[u].l || b > agents[u].r) ++dViols;
            for (int k = a + 1; k <= b; ++k) {
                if (k <= agents[pi[k]].r && (k - 1) > agents[pi[k]].r) ++dViols;
            }

            double dG = 0.0, dE = 0.0;
            if (a > 1) {
                dG += S[pi[a - 1]][pi[a + 1]] - S[pi[a - 1]][u];
                dE += R[pi[a - 1]][pi[a + 1]] - R[pi[a - 1]][u];
            }
            dG += S[pi[b]][u] - S[u][pi[a + 1]];
            dE += R[pi[b]][u] - R[u][pi[a + 1]];
            if (b < N) {
                dG += S[u][pi[b + 1]] - S[pi[b]][pi[b + 1]];
                dE += R[u][pi[b + 1]] - R[pi[b]][pi[b + 1]];
            }

            long long sumMidPin = bitPin.rangeQuery(a + 1, b);
            long long sumMidO = bitO.rangeQuery(a + 1, b);
            int128 dCost = (int128)agents[u].pIn * sumMidO - (int128)agents[u].O * sumMidPin;

            double curEval = evalObj(curG, curE, curCost, curViols, penaltyW);
            double newEval = evalObj(curG + dG, curE + dE, curCost + dCost, curViols + dViols, penaltyW);
            double diff = newEval - curEval;

            bool accept = greedyOnly ? (diff > 1e-12)
                                     : (diff >= 0.0 || (temp > 1e-12 && diff > -10.0 * temp && nextDouble() < exp(diff / temp)));
            if (!accept) return false;

            for (int k = a; k < b; ++k) {
                pi[k] = pi[k + 1];
                pos[pi[k]] = k;
            }
            pi[b] = u;
            pos[u] = b;
            for (int k = a; k <= b; ++k) {
                long long curO_k = bitO.rangeQuery(k, k);
                long long curP_k = bitPin.rangeQuery(k, k);
                bitO.add(k, agents[pi[k]].O - curO_k);
                bitPin.add(k, agents[pi[k]].pIn - curP_k);
            }

            curG += dG;
            curE += dE;
            curCost += dCost;
            curViols += dViols;
            maybeUpdateBest();
            return true;
        } else {
            // b < a
            for (int pred : revAdj[u]) {
                if (pos[pred] >= b) return false;
            }
            for (int k = b; k < a; ++k) {
                if (k + 1 > agents[pi[k]].r) return false;
            }
            if (a < agents[u].l || a > agents[u].r) --dViols;
            if (b < agents[u].l || b > agents[u].r) ++dViols;
            for (int k = b; k < a; ++k) {
                if (k >= agents[pi[k]].l && (k + 1) < agents[pi[k]].l) ++dViols;
            }

            double dG = 0.0, dE = 0.0;
            if (b > 1) {
                dG += S[pi[b - 1]][u] - S[pi[b - 1]][pi[b]];
                dE += R[pi[b - 1]][u] - R[pi[b - 1]][pi[b]];
            }
            dG += S[u][pi[b]] - S[pi[a - 1]][u];
            dE += R[u][pi[b]] - R[pi[a - 1]][u];
            if (a < N) {
                dG += S[pi[a - 1]][pi[a + 1]] - S[u][pi[a + 1]];
                dE += R[pi[a - 1]][pi[a + 1]] - R[u][pi[a + 1]];
            }

            long long sumMidPin = bitPin.rangeQuery(b, a - 1);
            long long sumMidO = bitO.rangeQuery(b, a - 1);
            int128 dCost = (int128)agents[u].O * sumMidPin - (int128)agents[u].pIn * sumMidO;

            double curEval = evalObj(curG, curE, curCost, curViols, penaltyW);
            double newEval = evalObj(curG + dG, curE + dE, curCost + dCost, curViols + dViols, penaltyW);
            double diff = newEval - curEval;

            bool accept = greedyOnly ? (diff > 1e-12)
                                     : (diff >= 0.0 || (temp > 1e-12 && diff > -10.0 * temp && nextDouble() < exp(diff / temp)));
            if (!accept) return false;

            for (int k = a; k > b; --k) {
                pi[k] = pi[k - 1];
                pos[pi[k]] = k;
            }
            pi[b] = u;
            pos[u] = b;
            for (int k = b; k <= a; ++k) {
                long long curO_k = bitO.rangeQuery(k, k);
                long long curP_k = bitPin.rangeQuery(k, k);
                bitO.add(k, agents[pi[k]].O - curO_k);
                bitPin.add(k, agents[pi[k]].pIn - curP_k);
            }

            curG += dG;
            curE += dE;
            curCost += dCost;
            curViols += dViols;
            maybeUpdateBest();
            return true;
        }
    };

    // Helper to shift an adjacent pair (pi[a], pi[a+1]) forward to dest (where a + 1 < dest <= N)
    auto tryPairShiftForward = [&](int a, int dest, double temp, double penaltyW) -> bool {
        if (a < 1 || dest <= a + 1 || dest > N) return false;
        int u1 = pi[a], u2 = pi[a + 1];
        if (dest - 1 < agents[u1].l || dest - 1 > agents[u1].r) return false;
        if (dest < agents[u2].l || dest > agents[u2].r) return false;

        for (int succ : adj[u1]) if (pos[succ] <= dest) return false;
        for (int succ : adj[u2]) if (pos[succ] <= dest) return false;
        for (int k = a + 2; k <= dest; ++k) {
            if (k - 2 < agents[pi[k]].l) return false;
        }

        // Apply on a temporary/rebuilt slice safely
        vector<int> prevPi = pi;
        int idx = a;
        for (int k = a + 2; k <= dest; ++k) pi[idx++] = pi[k];
        pi[idx++] = u1;
        pi[idx++] = u2;

        double newG = 0.0, newE = 0.0;
        int128 newCost = 0;
        int newViols = 0;
        long long T = L0;
        for (int k = 1; k <= N; ++k) {
            int x = pi[k];
            if (k < agents[x].l || k > agents[x].r) ++newViols;
            newCost += (int128)agents[x].pIn * T + (int128)agents[x].pOut * agents[x].O;
            T += agents[x].O;
            if (k < N) {
                newG += S[x][pi[k + 1]];
                newE += R[x][pi[k + 1]];
            }
        }

        double curEval = evalObj(curG, curE, curCost, curViols, penaltyW);
        double newEval = evalObj(newG, newE, newCost, newViols, penaltyW);
        double diff = newEval - curEval;

        if (diff >= 0.0 || (temp > 1e-12 && diff > -10.0 * temp && nextDouble() < exp(diff / temp))) {
            curG = newG;
            curE = newE;
            curCost = newCost;
            curViols = newViols;
            for (int k = 1; k <= N; ++k) pos[pi[k]] = k;
            bitO = Fenwick(N);
            bitPin = Fenwick(N);
            for (int k = 1; k <= N; ++k) {
                bitO.add(k, agents[pi[k]].O);
                bitPin.add(k, agents[pi[k]].pIn);
            }
            maybeUpdateBest();
            return true;
        }

        pi = move(prevPi);
        return false;
    };

    // Auto-calibrate initial temperature from sampled valid moves
    double baseTemp = 0.02;
    if (N >= 2) {
        vector<double> diffs;
        diffs.reserve(256);
        double baseEval = evalObj(curG, curE, curCost, curViols, 150.0);
        for (int s = 0; s < 400; ++s) {
            int a = (rng() % (N - 1)) + 1;
            int b = min(N, a + (int)(rng() % max(2, N / 4)) + 1);
            if (a == b) continue;
            int u = pi[a], v = pi[b];
            bool ok = true;
            if (b == a + 1) {
                if (hasEdge[u][v]) ok = false;
            } else {
                for (int pred : revAdj[v]) if (pos[pred] >= a) ok = false;
                for (int succ : adj[v]) if (pos[succ] <= a) ok = false;
                for (int pred : revAdj[u]) if (pos[pred] >= b) ok = false;
                for (int succ : adj[u]) if (pos[succ] <= b) ok = false;
            }
            if (!ok) continue;
            swap(pi[a], pi[b]);
            double g2 = 0.0, e2 = 0.0;
            int128 c2 = 0;
            int v2 = 0;
            long long T = L0;
            for (int k = 1; k <= N; ++k) {
                int x = pi[k];
                if (k < agents[x].l || k > agents[x].r) ++v2;
                c2 += (int128)agents[x].pIn * T + (int128)agents[x].pOut * agents[x].O;
                T += agents[x].O;
                if (k < N) {
                    g2 += S[x][pi[k + 1]];
                    e2 += R[x][pi[k + 1]];
                }
            }
            swap(pi[a], pi[b]);
            double d = fabs(evalObj(g2, e2, c2, v2, 150.0) - baseEval);
            if (d > 1e-12) diffs.push_back(d);
        }
        if (!diffs.empty()) {
            nth_element(diffs.begin(), diffs.begin() + diffs.size() / 2, diffs.end());
            double med = diffs[diffs.size() / 2];
            baseTemp = min(0.25, max(1e-4, 1.5 * med));
        }
    }

    constexpr int BUCKETS = 512;
    auto buildSchedule = [&](double tStart, double tEnd, double pStart, double pEnd,
                             vector<double>& tTab, vector<double>& pTab) {
        tTab.resize(BUCKETS);
        pTab.resize(BUCKETS);
        double ratio = max(1e-6, tEnd / max(1e-12, tStart));
        for (int i = 0; i < BUCKETS; ++i) {
            double p = (double)i / (BUCKETS - 1);
            tTab[i] = tStart * pow(ratio, p);
            pTab[i] = pStart + (pEnd - pStart) * p;
        }
    };

    struct Stage {
        double endFrac;
        double tStart;
        double tEnd;
        double pStart;
        double pEnd;
        bool reheatFromBest;
    };

    vector<Stage> stages = {
        {0.45, baseTemp,        baseTemp * 0.02,  50.0,  250.0, false},
        {0.75, baseTemp * 0.25, baseTemp * 0.004, 250.0, 500.0, true},
        {0.92, baseTemp * 0.06, baseTemp * 1e-4,  500.0, 800.0, true},
    };

    const double totalTimeLimit = 4.35;
    const double annealEndTime = totalTimeLimit * 0.92;
    int maxWindow = max(2, N / 5);

    int stageIdx = 0;
    double stageStartTime = 0.0;
    double stageDuration = annealEndTime * stages[0].endFrac;
    vector<double> tempTable, penTable;
    buildSchedule(stages[0].tStart, stages[0].tEnd, stages[0].pStart, stages[0].pEnd, tempTable, penTable);

    double temp = tempTable[0];
    double penaltyW = penTable[0];
    int iter = 0;

    while (N >= 2) {
        if ((iter & 255) == 0) {
            double elapsed = chrono::duration<double>(chrono::steady_clock::now() - startTime).count();
            if (elapsed >= annealEndTime) break;

            while (stageIdx + 1 < (int)stages.size() &&
                   elapsed >= annealEndTime * stages[stageIdx].endFrac) {
                stageStartTime = annealEndTime * stages[stageIdx].endFrac;
                ++stageIdx;
                stageDuration = max(1e-4, annealEndTime * stages[stageIdx].endFrac - stageStartTime);
                if (stages[stageIdx].reheatFromBest && bestValidScore > -1e17) {
                    pi = bestPi;
                    rebuildState(pi, curG, curE, curCost, curViols);
                }
                buildSchedule(stages[stageIdx].tStart, stages[stageIdx].tEnd,
                              stages[stageIdx].pStart, stages[stageIdx].pEnd,
                              tempTable, penTable);
            }

            double p = min(1.0, max(0.0, (elapsed - stageStartTime) / stageDuration));
            int bIdx = min(BUCKETS - 1, (int)(p * (BUCKETS - 1)));
            temp = tempTable[bIdx];
            penaltyW = penTable[bIdx];
        }
        ++iter;

        int r = rng() & 7;
        if (r < 3) {
            // Adjacent swap (0, 1, 2 -> 37.5% of moves)
            int a = (rng() % (N - 1)) + 1;
            trySwap(a, a + 1, temp, penaltyW, false);
        } else if (r < 5) {
            // Bounded or general swap (3, 4 -> 25% of moves)
            int a = (rng() % N) + 1;
            int b;
            if (rng() & 1) {
                int span = (rng() % maxWindow) + 1;
                b = min(N, a + span);
            } else {
                b = (rng() % N) + 1;
            }
            if (a > b) swap(a, b);
            trySwap(a, b, temp, penaltyW, false);
        } else if (r < 7) {
            // Single-element shift (5, 6 -> 25% of moves)
            int a = (rng() % N) + 1;
            int span = (rng() % maxWindow) + 1;
            int b = (rng() & 1) ? min(N, a + span) : max(1, a - span);
            tryShift(a, b, temp, penaltyW, false);
        } else {
            // Pair shift forward (7 -> 12.5% of moves)
            if (N >= 4) {
                int a = (rng() % (N - 2)) + 1;
                int dest = min(N, a + 2 + (int)(rng() % maxWindow));
                tryPairShiftForward(a, dest, temp, penaltyW);
            }
        }
    }

    // Stage 4: Deterministic greedy hill-climbing polish on best feasible solution
    if (N >= 2 && bestValidScore > -1e17) {
        pi = bestPi;
        rebuildState(pi, curG, curE, curCost, curViols);
        bool improved = true;
        int polishIter = 0;
        while (improved) {
            improved = false;
            for (int a = 1; a < N; ++a) {
                if ((++polishIter & 127) == 0) {
                    double elapsed = chrono::duration<double>(chrono::steady_clock::now() - startTime).count();
                    if (elapsed >= totalTimeLimit) {
                        improved = false;
                        a = N;
                        break;
                    }
                }
                if (trySwap(a, a + 1, 0.0, 1000.0, true)) {
                    improved = true;
                }
                int maxB = min(N, a + 8);
                for (int b = a + 2; b <= maxB; ++b) {
                    if (tryShift(a, b, 0.0, 1000.0, true)) {
                        improved = true;
                    }
                }
            }
        }
    }

    for (int k = 1; k <= N; ++k) {
        cout << bestPi[k] << (k == N ? '\n' : ' ');
    }
    return 0;
}