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


int minCost(vector<int> &nums) {
    int n = nums.size();

    vector<int> pref(n), suff(n);

    bool start = false;
    for (int i = 1; i < n - 1; i++) {
        if (nums[i] != nums[0]) start = true;

        if (start) {
            pref[i] = i * nums[i];
        }
    }

    start = false;
    for (int i = n - 2; i > 0; i--) {
        if (nums[i] != nums[n - 1]) start = true;

        if (start) {
            suff[i] = (n - 1 - i) * nums[i];
        }
    }

    print(pref);
    print(suff);


    int prev = -1;
    int ans = 1e18;

    int pre = -1, suf = -1;
    for (int i = 1; i < n - 1; i++) {
        pre = pref[i], suf = suff[i];

        while (i < n - 2 && nums[i] == nums[i + 1]) {
            i++;
        }

        suf = suff[i];

        print(pre, suf);

        ans = min(ans, pre + suf);
    }


    return ans;
}


/*
Final Submission: 

#define ll long long

class Solution {
public:
    long long minCost(vector<int>& nums) {
        ll n = nums.size();

        vector<ll> pref(n), suff(n);

        bool start = false;
        for (ll i = 1; i < n - 1; i++) {
            if (nums[i] != nums[0]) start = true;

            if (start) {
                pref[i] = i * nums[i];
            }
        }

        start = false;
        for (int i = n - 2; i > 0; i--) {
            if (nums[i] != nums[n - 1]) start = true;

            if (start) {
                suff[i] = (n - 1 - i) * nums[i];
            }
        }

        //print(pref);
        //print(suff);


        ll prev = -1;
        ll ans = 1e18;

        ll pre = -1, suf = -1;
        for (int i = 1; i < n - 1; i++) {
            pre = pref[i], suf = suff[i];

            while (i < n - 2 && nums[i] == nums[i + 1]) {
                i++;
            }

            suf = suff[i];

            //print(pre, suf);

            ans = min(ans, pre + suf);
        }


        return ans;
    }
};

*/


int32_t main () {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif    
    
    vector<int> nums = {3, 4, 4, 5, 4, 4, 3};
    cout << minCost(nums) << endl;


    return 0;
}