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
vector<pair<int, int>> beauty;
vector<vector<int>> dp;

// here dp[v][0] = max beauty sum when we let v take on left beauty
// dp[v][1] = max beauty sum when v gets right

void dfs (int s, int p) {

    for (auto u : adj[s]) {
        if (u == p) continue;
        dfs(u, s);

        // we select cur left: you can choose right or left of the child (but not max of both)
        dp[s][0] += max(dp[u][0] + abs(beauty[s].first - beauty[u].first), dp[u][1] + abs(beauty[s].first - beauty[u].second));
        
        // choose right
        dp[s][1] += max(dp[u][0] + abs(beauty[s].second - beauty[u].first), dp[u][1] + abs(beauty[s].second - beauty[u].second));
    }
       
}



int32_t main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif    
    
    int t; cin >> t;
    while (t--) {
        cin >> n;

        adj = vector<vector<int>> (n);
        beauty = vector<pair<int, int>> (n);
        dp = vector<vector<int>> (n, vector<int> (2));

        for (int i = 0; i < n; i++) {
            cin >> beauty[i].first >> beauty[i].second;
        }
        for (int i = 0; i < n - 1; i++) {
            int a, b; cin >> a >> b; a--, b--;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        dfs (0, -1);

        print(dp);

        cout << max (dp[0][0], dp[0][1]) << endl;
    }


    return 0;
}