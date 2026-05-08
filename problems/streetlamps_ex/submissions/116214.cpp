/*input
5 7
11011
query 1 2
query 1 2
query 1 6
query 3 4
toggle 3
query 3 4
query 1 6
*/
#include<bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree<long long,null_type,less_equal<long long>,rb_tree_tag,tree_order_statistics_node_update> indexed_set;
#pragma GCC optimize("Ofast")
//#pragma GCC target("avx2")
//order_of_key #of elements less than x
// find_by_order kth element
using ll=long long;
using ld=long double;
using pii=pair<int,int>;
#define f first
#define s second
#define pb push_back
#define REP(i,n) for(int i=0;i<n;i++)
#define REP1(i,n) for(int i=1;i<=n;i++)
#define FILL(n,x) memset(n,x,sizeof(n))
#define ALL(_a) _a.begin(),_a.end()
#define sz(x) (int)x.size()
#define SORT_UNIQUE(c) (sort(c.begin(),c.end()),c.resize(distance(c.begin(),unique(c.begin(),c.end()))))
const ll maxn=3e5+5;
const ll maxlg=__lg(maxn)+2;
const ll INF64=4e18;
const int INF=0x3f3f3f3f;
int MOD=998244353;
const ld PI=acos(-1);
const ld eps=1e-9;
#define lowb(x) x&(-x)
#define MNTO(x,y) x=min(x,(__typeof__(x))y)
#define MXTO(x,y) x=max(x,(__typeof__(x))y)
template<typename T1,typename T2>
ostream& operator<<(ostream& out,pair<T1,T2> P){
    out<<P.f<<' '<<P.s;
    return out;
}
template<typename T>
ostream& operator<<(ostream& out,vector<T> V){
    REP(i,sz(V)) out<<V[i]<<((i!=sz(V)-1)?" ":"\n");
    return out;
}
ll mult(ll a,ll b){
    return a*b%MOD;
}
ll mult(ll a,ll b,ll mod){
    ll res=0;
    while(b){
        if(b&1) res=(res+a)%mod;
        a=(a+a)%mod;
        b>>=1;
    }
    return res;
}
ll mypow(ll a,ll b,ll mod){
    if(b<=0) return 1;
    a%=mod;
    ll res=1LL;
    while(b){
        if(b&1) res=(res*a)%mod;
        a=(a*a)%mod;
        b>>=1;
    }
    return res;
}

ll mypow(ll a,ll b){
    a%=MOD;
    if(a==0) return 0;
    if(b<=0) return 1;
    ll res=1LL;
    while(b){
        if(b&1) res=(res*a)%MOD;
        a=(a*a)%MOD;
        b>>=1;
    }
    return res;
}
int arr[maxn];
vector<pair<pii,pii>> qq;
int t;
int bit[maxn];
inline void upd(int p,int x){
    ++p;
    while(p<maxn){
        bit[p]+=x;
        p+=lowb(p);
    }
}
inline int query(int p){
    ++p;
    int ans=0;
    while(p){
        ans+=bit[p];
        p-=lowb(p);
    }
    return ans;
}
int ans[maxn];
void dnc(int l,int r,vector<pair<pii,pii>> &qq,vector<pair<int,pii>> &qr){
    if(l==r){
        return;
    }
    vector<pair<pii,pii>> lq,rq;
    vector<pair<int,pii>> lqr,rqr;
    int mid=(l+r)/2;
    for(auto x:qq){
        if(x.f.f<=mid) lq.pb(x); 
        else rq.pb(x);
    }
    for(auto x:qr){
        if(x.f<=mid) lqr.pb(x);
        else rqr.pb(x);
    }
    dnc(l,mid,lq,lqr),dnc(mid+1,r,rq,rqr);
    vector<pair<pii,int>> zl,zr;
    for(auto x:lq) zl.pb({x.s,x.f.s});
    for(auto x:rqr) zr.pb({x.s,x.f});
    sort(ALL(zr)),sort(ALL(zl));
    int p=0;
    for(auto x:zr){
        while(p<sz(zl) and zl[p].f.f<=x.f.f) upd(zl[p].f.s,zl[p].s),++p;
        ans[x.s]+=query(maxn-2)-query(x.f.s-1);
    }
    REP(j,p) upd(zl[j].f.s,-zl[j].s);
}
map<int,pii> mp;
inline void split(int x){
    auto it=prev(mp.upper_bound(x));
    if((*it).f!=x){
        if((*it).s.s){
            qq.pb({{t,t},{(*it).f,(*it).s.f}});
            qq.pb({{t,-t},{(*it).f,x-1}});
            qq.pb({{t,-t},{x,(*it).s.f}});
        }
        mp[x]=(*it).s;
        mp[(*it).f]={x-1,(*it).s.s};
    }
}
inline void upd(int l,int r,int x){
    ++r;
    split(l),split(r);
    auto it=mp.lower_bound(l),it2=mp.lower_bound(r);
    --r;
    if(it!=mp.begin() and (*prev(it)).s.s==x) l=(*prev(it)).f,--it;
    if(it2!=(mp.end()) and (*it2).s.s==x) r=(*it2).s.f,++it2;
   // cout<<(*it);
    for(auto x=it;x!=it2;x++){
        pii z=(*x).s;
        if(z.s) qq.pb({{t,t},{(*x).f,z.f}});
    }
    mp.erase(it,it2);
    mp[l]={r,x};
    if(x) qq.pb({{t,-t},{l,r}});
}
bool hv[maxn];
int main(){
    ios::sync_with_stdio(false),cin.tie(0);
    int n,q;
    cin>>n>>q;
    REP(i,n){
        char c;
        cin>>c;
        arr[i]=c-'0';
    }
    REP(i,n){
        int p=i;
        while(i<n and arr[i]==arr[p]) ++i;
        --i;
        if(arr[p]) qq.pb({{0,0},{p,i}});
        mp[p]={i,arr[p]};
    }
    vector<pair<int,pii>> qr;
    REP1(i,q){
        string S;
        int a;
        cin>>S>>a;
        --a;
        if(S[0]=='s'){
            t=i;
            int b,x;
            cin>>b>>x;
            --b;
            upd(a,b,x);
        }
        else{
            hv[i]=1;
            int b;
            cin>>b;
            b-=2;
            qr.pb({i,{a,b}});
            auto it=(mp.upper_bound(a));
            if(it!=mp.begin()){
                --it;
                if((*it).s.s and (*it).s.f>=b) ans[i]=i;
            }
        }
        //for(auto x:mp) cout<<x<<'\n';
        //cout<<'\n';
    }
    //for(auto x:qq) cout<<x<<'\n';
    dnc(0,q,qq,qr);
    REP1(i,q) if(hv[i]) cout<<ans[i]<<'\n';
}