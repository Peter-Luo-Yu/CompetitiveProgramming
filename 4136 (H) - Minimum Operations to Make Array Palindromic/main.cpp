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


int minOperations(vector<int>& nums) {
    int n = nums.size();
    
    // we have to coordinate compress the values in nums
    vector<int> temp = nums;
    sort(temp.begin(), temp.end());
    map<int, int> pos; // map val -> idx
    int idx = 0;
    for (int i = 0; i < n; i++) {
        if (pos.count(temp[i]) == 0) {
            pos[temp[i]] = idx;
            idx++;
        }
    }

    print(pos);

    DSU dsu;
    dsu.setup(pos.size());

    int ans = 0;

    for (int i = 0; i < n / 2; i++) {
        if (nums[i] != nums[n - i - 1]) {
            if (!dsu.same(pos[nums[i]], pos[nums[n - i - 1]])) {
                ans++;
                dsu.unite(pos[nums[i]], pos[nums[n - i - 1]]);
            }
        }
    }

    return ans;



    }


int32_t main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif    
    
    //vector<int> nums = {18,82,10,21,38,56,58,55,100,34,19,65,15,20,91,88,93,94,45,73,68,25,51,100,21,7,59,35,80,66,72,34,75,89,93,42,77,10,23,50,1,75,20,1,32,29,11,93,34,96,56,48,54,88,46,64,92,16,98,54,51,46,63,66,81,13,28,3,37,74,80,45,8,39,31,65,73,87,97,51,38,84,13,51,35,46,6,68,50,19,93,91,73,42,25,17,99,17,29,3,61,19,35,94,71,63,50,33,13,24,53,13,28,86,73,47,100,47,63,33,42,70,51};
    //vector<int> nums = {3, 1, 2, 3, 2, 1};
    //vector<int> nums = {45,107,759,54,948,551,181,162,805,30,497,528,119,73,917,241,739,456,607,594,334,430,204,766,694,920,334,236,798,113,334,234,101,243,756,423,891,205,385,913,226,76,483,600,497,56,912,447,149,222,951,625,466,183,397,383,140,469,738,199,648,368,999,277,208,344,131,33,709};
    
    vector<int> nums = {841,813,100,468,626,175,856,606,66,838,838,109,117,510,610,819,631,226,65,824,208,437,346,831,856,756,695,412,333,124,1000,701,590,559,141,330,857,988,813,219,783,47,608,178,344,65,124,281,145,776};
    
    print(minOperations(nums));


    return 0;
}