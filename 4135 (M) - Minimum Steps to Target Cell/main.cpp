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


int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        int n = grid.size();
        int m = grid[0].size();
        
        int x = target[0], y = target[1];

        int ans = 1e9;

        vector<vector<int>> dist (n, vector<int> (m, -1));
        queue<pair<int, int>> q;


        dist[x][y] = 0;
        q.push({x, y});
    
        while (!q.empty()) {
            pair<int, int> cur = q.front(); q.pop();

            int curX = cur.first, curY = cur.second;

            //print(curX, curY, grid[curX][curY]);

            if ((grid[curX][curY] & (1 << 0)) > 0) { // up
                //print("c1");
                if (curX == 0) {
                    ans = min(dist[curX][curY], ans);
                }
                else {
                    if (dist[curX - 1][curY] == -1) {

                        q.push({curX - 1, curY});
                        dist[curX - 1][curY] = dist[curX][curY] + 1;
                    }

                }
            }
            if ((grid[curX][curY] & (1 << 1)) > 0) { // right
                //print("c2");
                if (curY == m - 1) {
                    ans = min(dist[curX][curY], ans);
                }
                else {
                    if (dist[curX][curY + 1] == -1) {

                        q.push({curX, curY + 1});
                        dist[curX][curY + 1] = dist[curX][curY] + 1;
                    }
                }
            }
            if ((grid[curX][curY] & (1 << 2)) > 0) { // down
                //print("c3");
                if (curX == n - 1) {
                    ans = min(dist[curX][curY], ans);
                }
                else {
                    if (dist[curX + 1][curY] == -1) {

                        q.push({curX + 1, curY});
                        dist[curX + 1][curY] = dist[curX][curY] + 1;
                    }
                }
            }
            if ((grid[curX][curY] & (1 << 3)) > 0) { // left
                //print("c4");
                if (curY == 0) {
                    ans = min(dist[curX][curY], ans);
                }
                else {
                    if (dist[curX][curY - 1] == -1) {

                        q.push({curX, curY - 1});
                        dist[curX][curY - 1] = dist[curX][curY] + 1;
                    }
                }
            }


        }

        //print(dist);

        if (ans >= 1e9) {
            return -1;
        }
        else {
            return ans + 1;
        }
    }

int32_t main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif    
    
    
    vector<vector<int>> grid = {{1}};
vector<int> target = {0, 0};
    print(minStepsToTarget(grid, target));


    return 0;
}