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
    int type; // 0 = at, 1 = from, 2 = between
    string name, a, b;
    ll x = 0, y = 0;
};

void solve() {
    string s;
    vector<Rule> rules;
    unordered_map<string, pl> known;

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
            rules.pb({0, name, "", "", x, y});
        } else if (op == "between") {
            string a, andd, b;
            ss >> a >> andd >> b;
            rules.pb({2, name, a, b, 0, 0});
        } else {
            string from, a;
            ss >> from >> a;
            ll x = stoll(op.substr(0, op.find(',')));
            ll y = stoll(op.substr(op.find(',') + 1));
            rules.pb({1, name, a, "", x, y});
        }
    }

    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& r : rules) {
            if (r.type == 0) {
                if (!known.count(r.name)) {
                    known[r.name] = {r.x, r.y};
                    changed = true;
                }
            } else if (r.type == 1) {
                if (known.count(r.a) && !known.count(r.name)) {
                    known[r.name] = {known[r.a].fi + r.x, known[r.a].se + r.y};
                    changed = true;
                } else if (known.count(r.name) && !known.count(r.a)) {
                    known[r.a] = {known[r.name].fi - r.x, known[r.name].se - r.y};
                    changed = true;
                }
            } else {
                bool hn = known.count(r.name);
                bool ha = known.count(r.a);
                bool hb = known.count(r.b);
                if (!hn && ha && hb) {
                    known[r.name] = {(known[r.a].fi + known[r.b].fi) / 2, (known[r.a].se + known[r.b].se) / 2};
                    changed = true;
                } else if (hn && !ha && hb) {
                    known[r.a] = {2 * known[r.name].fi - known[r.b].fi, 2 * known[r.name].se - known[r.b].se};
                    changed = true;
                } else if (hn && ha && !hb) {
                    known[r.b] = {2 * known[r.name].fi - known[r.a].fi, 2 * known[r.name].se - known[r.a].se};
                    changed = true;
                }
            }
        }
    }

    for (auto i : known) {
        cout << i.fi << '\n';
    }

    //X = RDJ = RRP -> FTH
    //NGNMKJ and WRTHRV
    //JWJB

    //X is between NGNMKJ and WRTHRV
    //WRTHRV is -99,+21 from JMVDGF
    //SNHN is between FCB and NGNMKJ
        //SNHN is -142,+377 from HFF
        //SNHN is between BBGMG and PPHMS
        //HTPHB is between MFFF and RFPNVB =>BC MFFF = 2 * HTPHB - RFPNVB

    // HQ pata hai -> NRJSFT;
    //NRJSFT = (17599, 19080) + (-262, 62) = 
    auto add = [](pl a, pl b) -> pl { return {a.fi + b.fi, a.se + b.se}; };
    auto mid = [](pl a, pl b) -> pl { return {(a.fi + b.fi) / 2, (a.se + b.se) / 2}; };
    auto mir = [](pl m, pl a) -> pl { return {2 * m.fi - a.fi, 2 * m.se - a.se}; };

    //WRTHRV
    pl fd     = add(known["WRNCQR"], {21, -64});
    pl ntfmt  = mir(add(known["RVTWS"], {14, 204}), add(known["NMJ"], {259, 103}));
    pl cvtn   = mir(add(known["FPQ"], {203, -10}), known["TMBTS"]);
    pl gnnkw  = add(mir(cvtn, known["NSR"]), {224, -102});
    pl ntfhj  = add(mir(known["CHHBQS"], known["THVDM"]), {-137, -32});
    pl mfnkt  = mid(ntfmt, mir(gnnkw, ntfhj));
    pl wrthrv = add(mid(mfnkt, fd), {-99, 21});

    //SNHN
    pl bc   = mir(add(known["NCNK"], {55, 96}), known["RFPNVB"]);
    pl nbk  = add(mid(add(known["VHTH"], {-117, -156}), known["PS"]), {346, 58});
    pl snhn = add(mir(nbk, bc), {281, 220});

    //FCB
    //NKMM
    pl shkrkg = add(mir(add(known["WJC"], {638, 968}), known["BVDM"]), {64, 100});
    pl mdmr   = mid(known["RVHPWW"], known["DGSTMW"]);
    pl gfq    = add(known["HNMSD"], {-364, -139});
    pl wcrg   = add(known["BTGV"], {-291, 438});
    pl mvwp   = mir(known["PHHGB"], add(known["CCWW"], {-84, 70}));
    pl mdmk   = add(mid(known["TGT"], add(mid(wcrg, mvwp), {-135, -26})), {27, 274});
    pl dpf    = mir(mid(gfq, mdmk), known["TJJ"]);
    pl rhw    = mid(mid(known["QHWHF"], known["PGM"]), known["VMGDC"]);
    pl bnhrt  = add(mid(known["PMD"], mir(rhw, known["CB"])), {-419, 478});
    pl crmmw  = add(mir(mir(mdmr, dpf), bnhrt), {142, -352});
    pl nkmm   = mid(crmmw, shkrkg);

    //FW
    pl nrjsft = add(known["HQ"], {-262, 62});
    pl mwd    = add(known["MCJHH"], {-211, 285});
    pl qjghv  = mir(mir(add(known["BK"], {-93, 272}), known["SKNVM"]), known["QKGP"]);
    pl fnb    = add(mid(mid(known["JKRSM"], known["KDQRFN"]), known["PPR"]), {246, 194});
    pl mgdtd  = mir(add(mid(mwd, qjghv), {165, 259}), fnb);
    pl njkjpg = add(mid(nrjsft, mgdtd), {-173, 2});

    pl bjk    = mid(add(known["SRKK"], {90, 65}), add(known["DJF"], {74, 217}));
    pl jkwcp  = mid(add(mir(bjk, known["BPSM"]), {-58, -70}), known["SSSGFQ"]);
    pl dmk    = mir(jkwcp, njkjpg);

    pl pks    = add(mid(known["HPFG"], known["JQC"]), {276, -297});
    pl vpbd   = mid(add(known["MCRB"], {-405, 11}), known["DPJD"]);
    pl pcsjfp = mid(mid(vpbd, known["TCBRBH"]), add(known["HCQS"], {-57, 94}));
    pl jfprq  = add(mid(known["PKND"], add(known["QDFPB"], {186, -58})), {45, 369});
    pl gtbbbs = mir(add(known["TB"], {109, 108}), known["WCQSQS"]);
    pl sdf    = mir(known["GCBW"], add(known["NMT"], {-4, 265}));
    pl ft     = mir(sdf, add(known["JGRBKQ"], {-110, 57}));
    pl wqrdt  = add(mir(ft, known["RFRP"]), {171, -95});
    pl kpf    = mir(known["WR"], mid(jfprq, mir(gtbbbs, wqrdt)));
    pl nvw    = add(mid(mid(kpf, pcsjfp), pks), {88, -388});

    pl fcb    = add(mir(nkmm, mir(dmk, nvw)), {-40, 283});

    //X
    pl ngnmkj = mir(snhn, fcb);
    pl X      = mid(ngnmkj, wrthrv);
    cout << "X: " << X.fi << ',' << X.se << '\n';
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