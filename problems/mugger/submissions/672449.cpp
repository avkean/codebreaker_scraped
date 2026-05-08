#include <bits/stdc++.h>
using namespace std;
#define ll long long

typedef pair<ll,ll> ii;
const ll mod=1e9+7;
const ll maxn=5e4+5;
const ll inf=1e15;
struct line{
    ll m,c;
    line(){
        m=0,c=-3e18;
    }
    line(ll _m, ll _c){
        m=_m;
        c=_c;
    }
    ll operator ()(ll x){
        return m*x+c;
    }
};
struct node{
    ll s,e,m;
    line val;
    node *l,*r;
    node(ll _s, ll _e){
        s=_s;
        e=_e;
        m=(s+e)>>1;
        l= nullptr,r= nullptr;
    }
    void create(){
        l=new node(s,m);
        r=new node(m+1,e);
    }
    void upd(line a){
        if (a(s)>val(s)) swap(a,val); //keep the first s first
        if (val(e)>a(e)) return; //line wins everytime
        //val(s)>=a(s) always
        if (s==e) return;
        if (l==nullptr){
            create();
        }
        if (val(m)>a(m)){
            r->upd(a);
        } else{
            swap(a,val);
            l->upd(a);
        }
    }
    ll query(ll p){
        if (s==e) return val(p);
        if (l==nullptr) return val(p);
        if (p<=m) return max(val(p),l->query(p));
        return max(val(p),r->query(p));
    }
}*root;
#define int long long
signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n; cin >> n;
    root=new node(-1e9-5,1e9+5);
    ll a[n]; for (int i = 0; i < n; i++) cin >> a[i];
    ll d[n]; for (int i = 0; i < n; i++) cin >> d[i];
    ll dp[n];
    dp[0] = a[0];
    root->upd(*new line(2*d[0], -d[0]*d[0]+dp[0]));
    for (int i = 1; i < n; i++) {
        dp[i] = max(a[i], root->query(d[i])+a[i]-d[i]*d[i]);
        root->upd(*new line(2*d[i], dp[i]-d[i]*d[i]));
    }
    int ans = 0;
    for (int i = 0; i < n; i++) ans = max(ans, dp[i]);
    cout << ans;
}