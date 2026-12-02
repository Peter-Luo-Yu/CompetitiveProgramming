//#define LOCAL

#include <bits/stdc++.h>
using namespace std;

#ifdef LOCAL
#define print(...) debug(#__VA_ARGS__, __VA_ARGS__)
#define space cerr << "----------" << endl;
#else
#define print(...) 6
#define space 7
#endif

template<typename T, typename S> ostream& operator << (ostream &os, const pair<T, S> &p);
template<typename C, typename T = decay<decltype(*begin(declval<C>()))>, typename enable_if<!is_same<C, string>::value>::type* = nullptr> ostream& operator << (ostream &os, const C &c);

template<typename T, typename S> ostream& operator << (ostream &os, const pair<T, S> &p) {return os << "(" << p.first << ", " << p.second << ")";}
template<typename C, typename T, typename enable_if<!is_same<C, string>::value>::type*> ostream& operator << (ostream &os, const C &c) {bool f = true; os << "["; for (const auto &x : c) {if (!f) os << ", "; f = false; os << x;} return os << "]";}

template<typename T> void debug(string s, T x) {cerr << "\033[1;35m" << s << "\033[0;32m = \033[33m" << x << "\033[0m\n";}
template<typename T, typename... Args> void debug(string s, T x, Args... args) {for (int i=0, b=0; i<(int)s.size(); i++) if (s[i] == '(' || s[i] == '{') b++; else
if (s[i] == ')' || s[i] == '}') b--; else if (s[i] == ',' && b == 0) {cerr << "\033[1;35m" << s.substr(0, i) << "\033[0;32m = \033[33m" << x << "\033[31m | "; debug(s.substr(s.find_first_not_of(' ', i + 1)), args...); break;}}

#define int long long
#define lll __int128_t
#define ld long double
#define endl "\n"

int gcd(int a, int b) {
    if (!a || !b)
        return a | b;
    unsigned shift = __builtin_ctz(a | b);
    a >>= __builtin_ctz(a);
    do {
        b >>= __builtin_ctz(b);
        if (a > b)
            swap(a, b);
        b -= a;
    } while (b);
    return a << shift;
}

struct BinaryLift {
    int n, l, timer;
    vector<int> tin, tout, depth;
    vector<vector<int>> adj, up;

    BinaryLift(vector<vector<int>> &g) {
        n = g.size();
        adj = g;
        preprocess(0);
    }

    void preprocess(int root) {
        tin.resize(n);
        tout.resize(n);
        depth.resize(n);
        timer = 0;
        l = ceil(log2(n));
        up.assign(n, vector<int>(l + 1));
        dfs(root, root);
    }

    void dfs(int v, int p) {
        tin[v] = ++timer;
        depth[v] = (v == p ? 0 : depth[p] + 1);

        up[v][0] = p;

        for (int i = 1; i <= l; ++i) {
            up[v][i] = up[up[v][i-1]][i-1];
        }

        for (int u : adj[v]) {
            if (u != p) {
                dfs(u, v);
            }
        }

        tout[v] = ++timer;
    }

    bool is_ancestor(int u, int v) {
        return tin[u] <= tin[v] && tout[u] >= tout[v];
    }

    int lca(int u, int v) {
        if (is_ancestor(u, v))
            return u;
        if (is_ancestor(v, u))
            return v;

        for (int i = l; i >= 0; --i) {
            if (!is_ancestor(up[u][i], v))
                u = up[u][i];
        }

        return up[u][0];
    }

    int dist(int u, int v) {
        return depth[u] + depth[v] - 2 * depth[lca(u, v)];
    }

    // Returns -1 if the k-th ancestor does not exist.
    int kth_ancestor(int v, int k) {
        if (depth[v] < k) return -1;

        for (int i = l; i >= 0; --i) {
            if (k & (1LL << i)) {
                v = up[v][i];
            }
        }

        return v;
    }
};



int N = 1e5 + 5;
vector<vector<int>> adj (N);
vector<vector<int>> dp (N, vector<int> (505));
int ans = 0;

int n, k;

void dfs (int s, int p) {

    dp[s][0] = 1;
    for (auto u : adj[s]) {
        if (u == p) continue;
        dfs(u, s);

        // remember since we merge the child after counting
        // dp[s][i] is disjoint from dp[u][j]

        for (int i = 0; i < k; i++) {
            ans += (dp[s][i] * dp[u][k - i - 1]);
        }
        for (int i = 0; i < k; i++) {
            dp[s][i + 1] += dp[u][i];
        }


    }
}


int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    cin >> n >> k;

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(0, -1);
    
    cout << ans << endl;
    

    return 0;
}