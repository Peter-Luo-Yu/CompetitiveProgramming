#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static unsigned long long rs = 88172645463325252ULL;
static inline unsigned long long rnd() {
    rs ^= rs << 7; rs ^= rs >> 9; return rs;
}
static inline double rnd01() { return (rnd() >> 11) * (1.0 / 9007199254740992.0); }

int main() {
    auto t0 = chrono::steady_clock::now();
    auto el = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };

    string buf;
    {
        static char tmp[1 << 16];
        size_t r;
        while ((r = fread(tmp, 1, sizeof(tmp), stdin)) > 0) buf.append(tmp, r);
    }
    const char* p = buf.c_str();
    auto nd = [&]() { char* e; double v = strtod(p, &e); p = e; return v; };
    int n = (int)nd();
    ll L0 = (ll)nd();
    ll B = (ll)nd();
    vector<double> Q(n);
    vector<ll> O(n), pin(n), pout(n);
    double Qs = 0;
    for (int i = 0; i < n; i++) {
        Q[i] = nd(); O[i] = (ll)nd(); pin[i] = (ll)nd(); pout[i] = (ll)nd();
        Qs += Q[i];
    }
    vector<double> S((size_t)n * n), R((size_t)n * n);
    for (int i = 0; i < n * n; i++) S[i] = nd();
    for (int i = 0; i < n * n; i++) R[i] = nd();
    int m = (int)nd();
    vector<vector<char>> edge(n, vector<char>(n, 0));
    vector<vector<int>> succ(n), pred(n);
    for (int i = 0; i < m; i++) {
        int u = (int)nd() - 1, v = (int)nd() - 1;
        edge[u][v] = 1; succ[u].push_back(v); pred[v].push_back(u);
    }
    vector<int> lo(n), hi(n);
    for (int i = 0; i < n; i++) { lo[i] = (int)nd() - 1; hi[i] = (int)nd() - 1; }

    vector<int> topo, indeg(n);
    for (int i = 0; i < n; i++) indeg[i] = pred[i].size();
    {
        queue<int> q;
        for (int i = 0; i < n; i++) if (!indeg[i]) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop(); topo.push_back(u);
            for (int v : succ[u]) if (--indeg[v] == 0) q.push(v);
        }
    }
    vector<int> er(lo), dl(hi);
    for (int u : topo) for (int v : succ[u]) er[v] = max(er[v], er[u] + 1);
    for (int i = n - 1; i >= 0; i--) {
        int u = topo[i];
        for (int v : succ[u]) dl[u] = min(dl[u], dl[v] - 1);
    }
    vector<int> ord;
    {
        vector<int> cnt(n);
        for (int i = 0; i < n; i++) cnt[i] = pred[i].size();
        vector<char> used(n, 0);
        for (int k = 0; k < n; k++) {
            int best = -1;
            for (int i = 0; i < n; i++) {
                if (used[i] || cnt[i] > 0 || er[i] > k) continue;
                if (best < 0 || dl[i] < dl[best] ||
                    (dl[i] == dl[best] && O[i] * pin[best] < O[best] * pin[i])) best = i;
            }
            if (best < 0) {
                for (int i = 0; i < n; i++)
                    if (!used[i] && cnt[i] == 0) { best = i; break; }
            }
            used[best] = 1; ord.push_back(best);
            for (int v : succ[best]) cnt[v]--;
        }
    }
    vector<int> pos(n);
    for (int i = 0; i < n; i++) pos[ord[i]] = i;

    auto gS = [&](int u, int v) { return (u < 0 || v < 0) ? 0.0 : S[(size_t)u * n + v]; };
    auto gR = [&](int u, int v) { return (u < 0 || v < 0) ? 0.0 : R[(size_t)u * n + v]; };

    ll cost = 0, ctx = L0;
    double G = 0, E = 0;
    for (int k = 0; k < n; k++) {
        int a = ord[k];
        cost += pin[a] * ctx + pout[a] * O[a];
        ctx += O[a];
        if (k + 1 < n) { G += gS(a, ord[k + 1]); E += gR(a, ord[k + 1]); }
    }
    auto plain = [&](double g, double e, ll c) {
        return log(max(Qs + g, 1e-9)) - (double)c / B - 0.002 * e;
    };
    auto obj = [&](double g, double e, ll c) {
        double v = plain(g, e, c);
        if (c > B) v -= 50.0 * (double)(c - B) / B;
        return v;
    };
    double cur = obj(G, E, cost);
    vector<int> bestOrd = ord;
    double bestF = -1e18;
    bool haveBest = false;
    if (cost <= B) { bestF = cur; haveBest = true; }

    auto tryMove = [&](int x, int b, double& dG, double& dE, ll& dC) -> bool {
        int a = pos[x];
        if (b < lo[x] || b > hi[x] || a == b) return false;
        dC = 0;
        int pa = a > 0 ? ord[a - 1] : -1;
        int sa = a + 1 < n ? ord[a + 1] : -1;
        if (a < b) {
            for (int k = a + 1; k <= b; k++) {
                int y = ord[k];
                if (edge[x][y]) return false;
                if (k - 1 < lo[y]) return false;
                dC += pin[x] * O[y] - pin[y] * O[x];
            }
            int nb = b + 1 < n ? ord[b + 1] : -1;
            int ob = ord[b];
            dG = gS(pa, sa) + gS(ob, x) + gS(x, nb) - gS(pa, x) - gS(x, sa) - gS(ob, nb);
            dE = gR(pa, sa) + gR(ob, x) + gR(x, nb) - gR(pa, x) - gR(x, sa) - gR(ob, nb);
        } else {
            for (int k = b; k <= a - 1; k++) {
                int y = ord[k];
                if (edge[y][x]) return false;
                if (k + 1 > hi[y]) return false;
                dC += pin[y] * O[x] - pin[x] * O[y];
            }
            int pb = b > 0 ? ord[b - 1] : -1;
            int ob = ord[b];
            dG = gS(pa, sa) + gS(pb, x) + gS(x, ob) - gS(pa, x) - gS(x, sa) - gS(pb, ob);
            dE = gR(pa, sa) + gR(pb, x) + gR(x, ob) - gR(pa, x) - gR(x, sa) - gR(pb, ob);
        }
        return true;
    };
    auto applyMove = [&](int x, int b) {
        int a = pos[x];
        if (a < b) {
            for (int k = a; k < b; k++) { ord[k] = ord[k + 1]; pos[ord[k]] = k; }
        } else {
            for (int k = a; k > b; k--) { ord[k] = ord[k - 1]; pos[ord[k]] = k; }
        }
        ord[b] = x; pos[x] = b;
    };
    auto pickB = [&](int x) {
        int a = pos[x];
        int l = lo[x], h = hi[x];
        if (l >= h) return a;
        if ((rnd() & 7) == 0) return l + (int)(rnd() % (h - l + 1));
        int b = a + (int)(rnd() % 11) - 5;
        return max(l, min(h, b));
    };

    // calibrate temperature (no penalty)
    double avg = 0; int cn = 0;
    double base = plain(G, E, cost);
    for (int it = 0; it < 4000; it++) {
        int x = rnd() % n;
        int b = pickB(x);
        double dG, dE; ll dC;
        if (!tryMove(x, b, dG, dE, dC)) continue;
        avg += fabs(plain(G + dG, E + dE, cost + dC) - base); cn++;
    }
    if (cn) avg /= cn; else avg = 1e-3;
    if (avg < 1e-9) avg = 1e-6;
    double T0 = avg * 0.5, T1 = avg * 0.001;
    const double TL = 4.55;
    double T = T0;
    ll iter = 0;
    while (true) {
        if ((iter & 255) == 0) {
            double t = el();
            if (t > TL) break;
            T = T0 * pow(T1 / T0, t / TL);
        }
        iter++;
        int x = rnd() % n;
        int b = pickB(x);
        double dG, dE; ll dC;
        if (!tryMove(x, b, dG, dE, dC)) continue;
        double nf = obj(G + dG, E + dE, cost + dC);
        double d = nf - cur;
        if (d >= 0 || rnd01() < exp(d / T)) {
            applyMove(x, b);
            G += dG; E += dE; cost += dC; cur = nf;
            if (cost <= B && (!haveBest || cur > bestF)) {
                bestF = cur; bestOrd = ord; haveBest = true;
            }
        }
    }
    if (haveBest) ord = bestOrd;
    for (int i = 0; i < n; i++) printf("%d%c", ord[i] + 1, i + 1 < n ? ' ' : '\n');
    return 0;
}