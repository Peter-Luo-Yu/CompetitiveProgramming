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

#define ll long long
#define ld long double
#define endl "\n"

// topo sort

void dfs (int s, vector<vector<int>> &adj, vector<bool> &vis, vector<int> &topo) {
    if (vis[s]) return;
    vis[s] = true;
    for (auto u : adj[s]) dfs(u, adj, vis, topo);
    topo.push_back(s);
}


struct DSU {
    int n;
    vector<int> parent, sz;

    void setup (int x) {
        n = x;
        parent = sz = vector<int> (n);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            sz[i] = 1;
        }
    }

    int find (int x) {
        while (x != parent[x]) {
            x = parent[x];
        }
        return x;
    }

    bool same (int a, int b) {
        return find(a) == find(b);
    }

    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;

        if (sz[a] < sz[b]) swap (a, b);
        sz[a] += sz[b];
        parent[b] = a;
    }
};


struct SegmentTree {
    int n;
    vector<int> lazy, tree;
 
    void init(int x) {
        n = x;
        tree = lazy = vector<int> (4 * n);
    }
 
    void apply(int v, int len, int val) { // change tree[v] to val * len; 
        tree[v] += val * len;
        lazy[v] += val;
    }
 
    void push(int v, int l, int r) {
        int mid = (l + r) / 2;
        apply(2 * v, mid - l + 1, lazy[v]);
        apply(2 * v + 1, r - mid, lazy[v]);
        lazy[v] = 0;
    }
 
    void add(int v, int l, int r, int ql, int qr, int val) {
        if (qr < l || ql > r) return;
        if (ql <= l && r <= qr) {
            apply(v, r - l + 1, val);
        }
        else {
            push(v, l, r);
            int mid = (l + r) / 2;
            add(2 * v, l, mid, ql, qr, val);
            add(2 * v + 1, mid + 1, r, ql, qr, val);
            tree[v] = tree[2 * v] + tree[2 * v + 1]; // change to tree[2v] + tree[2v + 1]
        }
    }
 
    void add(int ql, int qr, int val) {
        add(1, 0, n - 1, ql, qr, val);
    }
 
    // sum actually returns the max now :)

    int sum(int v, int l, int r, int ql, int qr) {
        if (qr < l || ql > r) return 0; // change to 0
        if (ql <= l && r <= qr) {
            return tree[v];
        }
        else {
            push(v, l, r);
            int mid = (l + r) / 2;
            return max(sum(2 * v, l, mid, ql, qr), sum(2 * v + 1, mid + 1, r, ql, qr));
        }
    }
 
    int sum(int ql, int qr) {
        return sum(1, 0, n - 1, ql, qr);
    }
 
    int findk (int k) { // 0 indexed
        int v = 1, l = 0, r = n - 1;
 
        while (l < r) {
            push(v, l, r);
            int mid = (l + r) / 2;
            if (tree[2 * v] > k) { // left side has more than k active
                v = 2 * v;
                r = mid;
            }
            else {
                k -= tree[2 * v];
                v = 2 * v + 1;
                l = mid + 1;
            }
        }
 
        return l;
    }

    
    void build(int v, int l, int r, const vector<int>& a) { // set leaves from a[0..n-1]
        lazy[v] = 0;
        if (l == r) { tree[v] = a[l]; return; }
        int mid = (l + r) / 2;
        build(2 * v, l, mid, a);
        build(2 * v + 1, mid + 1, r, a);
        tree[v] = max(tree[2 * v], tree[2 * v + 1]);
    }

    void build(const vector<int>& a) {
        build(1, 0, n - 1, a);
    }

    void erase(int pos) {
        add(pos, pos, -(int) 1e12);
    }

    void set(int pos, int val) {
        add(pos, pos, sum(pos, pos) * -1);
        add(pos, pos, val);
    }


    // push every position in [ql, qr] whose value is >= T
    void collect(int v, int l, int r, int ql, int qr, int T, vector<int>& out) {
        if (qr < l || ql > r || tree[v] < T) return;
        if (l == r) { out.push_back((int)l); return; }
        push(v, l, r);
        int mid = (l + r) / 2;
        collect(2 * v, l, mid, ql, qr, T, out);
        collect(2 * v + 1, mid + 1, r, ql, qr, T, out);
    }

    void collect(int ql, int qr, int T, vector<int>& out) {
        collect(1, 0, n - 1, ql, qr, T, out);
    }
 
};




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




int gcd(int a, int b, int& x, int& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int d = gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

int main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // SMALLEST PRIME FACTOR

    int N = 1e2;
    vector<int> factors(N);

    for (int i = 2; i <= N; i++) {
		if (factors[i] == 0) {
			for (int j = i; j <= N; j += i) { factors[j] = i; }
		}
	}

    // DIJKSTRA
     
    vector<bool> vis (n);
    vector<ll> dist (n, 1e18);
    
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> pq; // distance - idx
 
    dist[0] = 0;
    vis[0] = true;
    pq.push({0, 0});
 
    while (!pq.empty()) {
        ll d = pq.top().first;
        ll cur = pq.top().second;
        pq.pop();
 
        // to not TLE
        if (d != dist[cur]) continue;
 
        for (auto next : adj[cur]) {
            if (vis[next.first]) continue;
 
            if (dist[cur] + next.second < dist[next.first]) {
                dist[next.first] = dist[cur] + next.second;
                pq.push({dist[next.first], next.first});
            }
        }
    }


    // Kruskals: unite if not the same

    for (auto e : edges) {
        if (!dsu.same(e.a, e.b)) {
            dsu.unite(e.a, e.b);
            ans += e.w;
        }
    }


    // mt

    mt19937 rng ((ll) new char);

    uniform_int_distribution<ll> rand (1, 5);

    cout << rand(rng) << endl;


    return 0;
}