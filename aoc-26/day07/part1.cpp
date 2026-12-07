// \|/          (__)    
//      `\------(oo)
//        ||    (__)
//        ||w--||     \|/
//    \|/
#include <bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include <sstream>
#include <unordered_map>

using namespace std;
using namespace __gnu_pbds;

#define pb push_back
#define eb emplace_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
#define ar array

#define pyes cout << "YES" << "\n";
#define pno cout << "NO" << "\n";
#define ALL(a) a.begin(),a.end()
#define RALL(a) a.rbegin(),a.rend()
#define SORT(a) sort(ALL(a))
#define RSORT(a) sort(RALL(a))
#define REV(a) reverse(ALL(a))
#define SZ(a) (int)(a.size())
#define UNQ(a) a.erase(unique(ALL(a)),a.end())
#define SUNQ(a) (sort(ALL(a)), a.erase(unique(ALL(a)), a.end()))
#define LB(a,x) (int)(lower_bound(ALL(a),x)-a.begin())
#define UB(a,x) (int)(upper_bound(ALL(a),x)-a.begin())
#define MIN(a) *min_element(ALL(a))
#define MAX(a) *max_element(ALL(a))

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using i128 = __int128_t;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using vi = vector<int>;
using vl = vector<ll>;
using vpi = vector<pair<int, int>>;

const ll MOD = 1000000007;
const ll MODD = 998244353;
const int INF=INT_MAX/2;
const ll LINF=LLONG_MAX/4;
const ld DINF=numeric_limits<ld>::infinity();
const ld EPS=1e-9;
const ld PI=acos(ld(-1));

int Bit(int mask, int b) { return (mask >> b) & 1; }

template<class T>
using PQ = priority_queue<T,vector<T>,greater<T>>;
template<class T>
using ordered_set = tree<T,null_type,less<T>,rb_tree_tag,tree_order_statistics_node_update>;

#define vv(T,a,n,...) vector<vector<T>> a(n,vector<T>(__VA_ARGS__))
#define vvv(T,a,n,m,...) vector<vector<vector<T>>> a(n,vector<vector<T>>(m,vector<T>(__VA_ARGS__)))
#define vvvv(T,a,n,m,k,...) vector<vector<vector<vector<T>>>> a(n,vector<vector<vector<T>>>(m,vector<vector<T>>(k,vector<T>(__VA_ARGS__))))

template<class T,class U>
bool ckmin(T &a,U b){return b<a?a=b,1:0;}
template<class T,class U>
bool ckmax(T &a,U b){return a<b?a=b,1:0;}
template<class T,class U>
T SUM(const U &a){return accumulate(ALL(a),T{});}

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
mt19937_64 rng64(chrono::steady_clock::now().time_since_epoch().count());

struct Rule {
    int type;// 0 = at, 1 = from, 2 = between
    ll x = 0, y = 0;
    string a, b;
};

void solve() {
    string s;
    unordered_map<string, Rule> rules;
    unordered_map<string, pl> memo;
    while (getline(cin, s)) {
        if (s.empty()) continue;
        stringstream ss(s);
        string name, is, op;
        ss >> name >> is >> op;

        if (op == "at") {
            string coords;
            ss >> coords;
            ll x = stoll(coords.substr(0, coords.find(',')));
            ll y = stoll(coords.substr(coords.find(',') + 1));
            rules[name] = {0, x, y, "", ""};
        } else if (op == "between") {
            string a, andd, b;
            ss >> a >> andd >> b;
            rules[name] = {2, 0, 0, a, b};
        } else {
            string from, a;
            ss >> from >> a;
            ll x = stoll(op.substr(0, op.find(',')));
            ll y = stoll(op.substr(op.find(',') + 1));
            rules[name] = {1, x, y, a, ""}; 
        }
    }

    auto func = [&](auto& self, const string& name) -> pl {
        if (memo.count(name)) { return memo[name]; }
        pl res;
        const Rule& r = rules[name];
        if (r.type == 0) {
            res = {r.x, r.y};
        } else if (r.type == 1) {
            auto [x, y] = self(self, r.a);
            res = {x + r.x, y + r.y};
        } else {
            auto [x1, y1] = self(self, r.a);
            auto [x2, y2] = self(self, r.b);
            res = {(x1 + x2) / 2, (y1 + y2) / 2};
        }
        return memo[name] = res;
    };

    auto [x, y] = func(func, "SHOVEL");
    cout << x << ',' << y << '\n';
}

signed main() {
//hmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmm
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t = 1;
//     cin >> t;
    for (int i = 0; i < t; i++) {
//         cout << "Case #" << i + 1 << ": ";
        solve();
    }
    return 0;
}