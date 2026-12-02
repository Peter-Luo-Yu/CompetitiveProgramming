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

int n;
vector<vector<int>> adj;
vector<int> dp, depth, subtreeSize; // depth is really height

void calc (int s, int p) {
    int sz = 1; // this trick fixes the leaf problem 
    int d = 0;
    for (auto u : adj[s]) {
        if (u == p) continue;
        calc (u, s);
        d = max(d, depth[u]);
        sz += subtreeSize[u];
    }

    depth[s] = d + 1;
    subtreeSize[s] = sz;
}


void dfs (int s, int p) {  
    int children = 0;  
    if (p == -1) {
        children++;
    }
    children += adj[s].size();

    print(children);

    if (children == 1) { // no children
        dp[s] = 0;
    }
    else if (children == 2) { // 1 child -> kill him and save the rest below
        for (auto u : adj[s]) {
            if (u != p) {
                dfs(u, s);
                dp[s] = subtreeSize[u] - 1;
            }
        }
        
    }
    else { // 2 children -> kill one save the other and vice versa
        int child1 = -1, child2 = -1;
        for (auto u : adj[s]) {
            if (u != p) {
                dfs(u, s);

                if (child1 == -1) {
                    child1 = u;
                }
                else {
                    child2 = u;
                }
            }
        }

        dp[s] = max(subtreeSize[child1] - 1 + dp[child2], subtreeSize[child2] - 1 + dp[child1]);
    }
}


int32_t main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif    
    
    // core of the problem is to realize that you always 
    // cut off 1 of the 2 edges extending from the infected root
    // dp[i] = ans if vertex i is infected

    int t; cin >> t;
    while (t--) {

        int n; cin >> n;
        adj = vector<vector<int>> (n);
        dp = vector<int> (n);
        depth = vector<int> (n); 
        subtreeSize = vector<int> (n);

        for (int i = 0; i < n - 1; i++) {
            int a, b; cin >> a >> b; a--, b--;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        calc(0, -1);

        print(depth);
        print(subtreeSize);

        dfs(0, -1);

        print(dp);

        cout << dp[0] << endl;

        space;

    }


    return 0;
}