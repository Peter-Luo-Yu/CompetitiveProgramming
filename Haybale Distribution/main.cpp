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
vector<int> arr, distEnd, distStart;

pair<int, int> calcCost (vector<int> &arr, int idx, int mid) {
    int costL = 1e12, costR = 1e12;
    if (idx < n) {
        if (arr[idx] == mid) {
            costL = (idx - 1 >= 0) ? distEnd[idx - 1] - (idx * (arr[n - 1] - mid)) : 0;
            costR = (idx + 1 < n) ? distStart[idx + 1] - ((n - idx - 1) * (mid - arr[0])): 0;
            
            //print(distStart[idx + 1], n - idx + 1, mid - arr[0]);

            print("c1", costL, costR);
        }
        else { // lowerbound goes to the first one greater or equal, so it leans right
            costL = (idx - 1 >= 0) ? distEnd[idx - 1] - (idx * (arr[n - 1] - mid)) : 0;
            costR = (idx < n) ? distStart[idx] - ((n - idx) * (mid - arr[0])): 0;

            print("c2", costL, costR);
        }
    }

    pair<int, int> res = {costL, costR};
    return res;
}

int32_t main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif    
    
    
    cin >> n;
    arr = vector<int> (n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    sort(arr.begin(), arr.end());

    distEnd = vector<int> (n);
    distStart = vector<int> (n);
    for (int i = 0; i < n; i++) {
        if (i == 0) distEnd[i] = abs(arr[n - 1] - arr[0]);
        else distEnd[i] = distEnd[i - 1] + abs(arr[n - 1] - arr[i]);
    }
    for (int i = n - 1; i >= 0; i--) {
        if (i == n - 1) distStart[i] = abs(arr[n - 1] - arr[0]);
        else distStart[i] = distStart[i + 1] + abs(arr[i] - arr[0]);
    }

    //print(distEnd);
    //print(distStart);


    int q; cin >> q;
    while (q--) {
        int a, b; cin >> a >> b;

        int l = arr[0], r = arr[n - 1];
        int ans = 1e18;
        while (l <= r) {
            // mid = y, where all the haybales are placed
            int mid1 = (l + r) / 2;
            int idx1 = lower_bound(arr.begin(), arr.end(), mid1) - arr.begin(); 

            int mid2 = mid1 + 1;
            int idx2 = lower_bound(arr.begin(), arr.end(), mid2) - arr.begin(); 

            print(mid1, idx1, mid2, idx2);

            pair<int, int> c1 = calcCost(arr, idx1, mid1);
            pair<int, int> c2 = calcCost(arr, idx2, mid2);

            int cost1 = a * c1.first + b * c1.second;
            int cost2 = a * c2.first + b * c2.second;

            print(cost1, cost2);


            ans = min(ans, min(cost1, cost2));
            if (cost1 <= cost2) {
                r = mid1 - 1; 
            }
            else {
                l = mid2 + 1;
            }

            //break;

        }

        cout << ans << endl;

        space;
    }



    return 0;
}