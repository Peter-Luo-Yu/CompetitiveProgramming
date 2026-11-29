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


#define ll long long
#define lll __int128_t
#define ld long double
#define endl "\n"


vector<long long> earliestActivationTimes(int n, vector<vector<int>>& edges, vector<int>& requiredSignals) {


    vector<vector<pair<ll, ll>>> adj (n);
    for (auto edge : edges) {
        adj[edge[0]].push_back({edge[1], edge[2]}); // v, weight
    }

    //print(adj);

    vector<bool> vis (n);
    vector<ll> earliest (n, -1); // time
    vector<ll> signals (n, 0); // tracks amt

    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll , ll>>> pq; // time, vertex
    pq.push({0, 0});
    earliest[0] = 0;

    while (!pq.empty()) {
        ll curT = pq.top().first;
        ll cur = pq.top().second;
        pq.pop();

        if (vis[cur]) continue;

        // Counter intuitive because it's still a "bfs" and we only update
        // after we push the signal.

        signals[cur]++; 

        //print(cur, curT, signals[cur]);
        if (signals[cur] >= requiredSignals[cur] || cur == 0) {
            earliest[cur] = curT;
            vis[cur] = true;


            for (auto next : adj[cur]) { // v, weight
                if (vis[next.first]) continue;

                //print(next);
                pq.push({curT + next.second, next.first});
            }
        }    

        
    }


    return earliest; 

}



int32_t main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif    
    
    int n = 5;
vector<vector<int>> edges = {{0,1,5},{0,2,4},{2,3,5},{2,4,1},{0,3,5}};
vector<int> requiredSignals = {1, 1, 1, 1, 1};


    vector<ll> ans = earliestActivationTimes(n, edges, requiredSignals);

    print(ans);


    return 0;
}