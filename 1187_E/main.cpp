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



int N = 2e5 + 5;
vector<vector<int>> adj (N);
vector<int> sz (N), dp (N), depth(N);


void calcSz (int u, int p) {
    int size = 1;
    for (auto v : adj[u]) {
        if (v == p) continue;
        depth[v] = depth[u] + 1;
        calcSz(v, u);
        size += sz[v];
    }
    sz[u] = size;
}


// dp[i] = the score for the subtree of i
void calcDp (int u, int p) {
    int score = 0;
    for (auto v : adj[u]) {
        if (v == p) continue;
        calcDp (v, u);
        score += dp[v];
    }

    dp[u] = score + sz[u];
}


int ans = -1e18;

void dfs (int u, int p) {
    ans = max (ans, dp[u]);

    for (auto v : adj[u]) {
        if (v == p) continue;

        // we are trying to make the child the new root
        // this is done by removing the child from the parent
        // and inserting the parent below the child
        
        // Step 1: cut off the child from the parent

        dp[u] -= dp[v];
        dp[u] -= sz[v];
        sz[u] -= sz[v];

        // Step 2: insert the parent below the child

        dp[v] += dp[u];
        dp[v] += sz[u];
        sz[v] += sz[u];

        dfs (v, u);


        // undo those 6 operations
        sz[v] -= sz[u];
        dp[v] -= sz[u];
        dp[v] -= dp[u];

        sz[u] += sz[v];
        dp[u] += sz[v];
        dp[u] += dp[v];
    }
}



int32_t main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif    
    

    int n; cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b; a--, b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // you can use an arbritary vertex
    // but all 3 have to be consistent with that vertex

    calcSz(0, -1);

    print(sz);
    print(depth);

    calcDp(0, -1);

    print(dp);

    // now using some fancy reroot
    dfs(0, -1);

    cout << ans << endl;



    return 0;
}