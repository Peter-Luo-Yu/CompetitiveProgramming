#define LOCAL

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

int MOD = 1e9 + 7;

int N = 1e5 + 5;
vector<vector<int>> adj (N), dp (N, vector<int> (3));
vector<int> color (N, -1);

void dfs (int s, int p) {
    // prod0 = dp[s][0]...
    int prod0 = 1, prod1 = 1, prod2 = 1;

    for (auto u : adj[s]) {
        if (u == p) continue;

        // compute the results for children first
        dfs (u, s);
        
        // sum the number of ways an INDIVIDUAL child can be colored 
        // multiply the sum across all children

        prod0 = (prod0 * (dp[u][1] + dp[u][2])) % MOD;
        prod1 = (prod1 * (dp[u][0] + dp[u][2])) % MOD;
        prod2 = (prod2 * (dp[u][0] + dp[u][1])) % MOD;
    }

    if (color[s] != -1) {
        for (int i = 0; i < 3; i++) {
            if (color[s] == i) {
                if (i == 0) {
                    dp[s][0] = prod0;
                }
                else if (i == 1) {
                    dp[s][1] = prod1;
                }
                else {
                    dp[s][2] = prod2;
                }
            }
            else {
                dp[s][i] = 0;
            }
        }
    }
    else {
        dp[s][0] = prod0;
        dp[s][1] = prod1;
        dp[s][2] = prod2;
    }

}

int32_t main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("barnpainting.in", "r", stdin);
        freopen("barnpainting.out", "w", stdout);
    #endif    
    
    int n, k; cin >> n >> k;
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b; a--, b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for (int i = 0; i < k; i++) {
        int v, c; cin >> v >> c; v--, c--;
        color[v] = c;
    }

    //print(color);

    dfs (0, -1);

    //print(dp);

    cout << (dp[0][0] + dp[0][1] + dp[0][2]) % MOD << endl;

    return 0;
}