// \|/          (__)    
//      `\------(oo)
//        ||    (__)
//        ||w--||     \|/
//    \|/
#include <bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include <queue>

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

map<int, int> bfs(int strt, const map<int, set<int>>& adj) {
    map<int, int> dist;
    queue<int> q;
    dist[strt] = 0;
    q.push(strt);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj.at(u)) {
            if (!dist.count(v)) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

void solve() {
    map<int, set<int>> adj;
    string s;
    while (cin >> s) {
        for (char& c : s) {
            if (c == '-' || c == ',') c = ' ';
        }
        stringstream ss(s);
        int u, v;
        ss >> u;
        while (ss >> v) {
            adj[u].insert(v);
            adj[v].insert(u);
        }
    }

    auto d = bfs(2026, adj);
    int d1 = d[1], d2 = d[2], d3 = d[3];

    for (int x = 47 - d1; x <= 47 + d1; x++) {
        int rem = d1 - abs(x - 47);
        for (int y : {30 - rem, 30 + rem}) {
            if (abs(x - 29) + abs(y - 59) == d2 &&
                abs(x - 56) + abs(y - 35) == d3) {
                cout << x << "," << y << '\n';
                //from this (34, 52) works
                //just brute force all the coordinates got lucky with 3rd try i suppose
                //idk how to orient this shit so just find all the coordinates which works for this is the best imo
                //yeah nice question
            }
        }
    }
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