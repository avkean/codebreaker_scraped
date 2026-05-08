#include<bits/stdc++.h>
#include<fstream>
using namespace std;
ifstream fin("HAMMING.INP");
ofstream fout("HAMMING.OUT");
#define sz(a) (int)a.size()
#define ll long long
#define pb push_back
#define forr(i, a, b) for(int i = a; i < b; i++)
#define dorr(i, a, b) for(int i = a; i >= b; i--)
#define ld long double
#define vt vector
#include<fstream>
#define fi first
#define se second
#define pll pair<ll, ll>
#define pii pair<int, int>
const ld PI = 3.14159265359;
using u128 = __uint128_t;
const int x[4] = {1, -1, 0, 0};
const int y[4] = {0, 0, 1, -1};
 const ll mod = 1e18 + 7, p =171, inf = 2e9;
const int mxn = 1e5 + 5, sq = 400;
struct DSU{
    vt<pii>past_p, past_sz;
    vt<int>checkpoint;
    int p[mxn + 1], sz[mxn + 1];
    void init(){
        for(int i = 1; i <= mxn; i++){
            p[i] = i; sz[i]  = 1; 
        }
        past_sz.clear(); past_p.clear(); checkpoint.clear();
    }
    int fp(int a){
        if(p[a] == a)return(a);
        return(fp(p[a]));
    }
    bool check(int u, int v){
        return(fp(u) == fp(v));
    }
    void unon(int a, int b){
       
        a = fp(a); b = fp(b);
        if(sz[a] < sz[b])swap(a, b);
        past_sz.pb({a, sz[a]}); past_p.pb({b, p[b]}); 
        if(a != b){
            sz[a] += sz[b]; p[b] = a;
        }
    }
    void rollback(){
        //int before = p[past_p.back().fi], after = past_p.back().se;
        //if(before != past_p.back().fi && after == past_p.back().fi)cnt++;
        p[past_p.back().fi] = past_p.back().se; past_p.pop_back();
        sz[past_sz.back().fi] = past_sz.back().se; past_sz.pop_back();
    }
    void save(){
        checkpoint.pb(past_sz.size());
    }
    void to_last(){
        while(past_sz.size() != checkpoint.back())rollback();
        checkpoint.pop_back();
    }
};
struct th{
    int a, b, c;
};
DSU dsu[10];
int n, q;
vt<th>st[4 * mxn + 1], query[mxn + 1];
int ans[mxn + 1];
void upd(int nd, int l, int r, int ql, int qr, int u, int v, int c){
    if(ql > r || qr < l)return;
    if(ql <= l && qr >= r){
        
        st[nd].pb({u, v, c}); return;
    }
    int mid = (l + r) >> 1;
    upd(nd << 1, l, mid, ql, qr, u, v, c); upd(nd << 1 | 1, mid + 1, r, ql, qr, u, v, c);
}
void solve(int nd, int l, int r){
    if(l > r)return;
    for(int i = 0; i < 10; i++){
        dsu[i].save(); 
    }
    for(auto [u, v, c]: st[nd]){
        
        for(int j = c; j < 10; j++){
            dsu[j].unon(u, v);
        }
    }
    
    if(l != r){
        int mid = (l + r) >> 1;
        solve(nd << 1, l, mid); solve(nd << 1 | 1, mid + 1, r);
    }else{
        for(auto [u, v, id]: query[l]){
        
        ans[id] = -1;
        for(int i = 0; i < 10; i++){
            
            if(dsu[i].check(u, v)){
                ans[id] = i;
                break;
            }
        }
    }
    }
    for(int i = 0; i < 10; i++){
        dsu[i].to_last();
    }
}
signed main()
{
     ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> n >> q;
    for(int i = 0; i < 10; i++){
        dsu[i].init();
    }
    map<pair<int, int>, pair<int, int>>mp;
    int tin = 0;
    for(int i = 0; i < q; i++){
        int idq; cin >> idq;
        if(idq == 0){
            int x, y, v; cin >> x >> y >> v;
            if(x > y)swap(x, y);
            mp[{x, y}] = make_pair(v, i);
        }else if(idq == 1){
            int x, y; cin >> x >> y; if(x > y)swap(x, y);
            auto [c, id] = mp[{x, y}]; mp.erase({x, y});
            upd(1, 0, q - 1, id, i, x, y, c);
        
        }else{
            int x, y; cin >> x >> y;
            query[i].pb({x, y, ++tin});
        }
    }
    
    for(auto i: mp){
        upd(1, 0, q - 1, i.se.se, q - 1, i.fi.fi, i.fi.se, i.se.fi);
    }
    solve(1, 0, q - 1);
    for(int i = 1; i <= tin; i++){
        cout << ans[i] << "\n";
    }
    
    return(0);
}
