/*input
5 5
1 1
2 2
3 3
4 4
5 5
1 5
1 5
2 4
5 3
1 3
*/
#include<bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree<long long,null_type,less_equal<long long>,rb_tree_tag,tree_order_statistics_node_update> indexed_set;
//#pragma GCC target("avx2")
//order_of_key #of elements less than x
// find_by_order kth element
using ll=long long;
using ld=long double;
using pii=pair<ll,ll>;
#define f first
#define s second
#define pb push_back
#define REP(i,n) for(int i=0;i<n;i++)
#define REP1(i,n) for(ll i=1;i<=n;i++)
#define FILL(n,x) memset(n,x,sizeof(n))
#define ALL(_a) _a.begin(),_a.end()
#define sz(x) (int)x.size()
#define SORT_UNIQUE(c) (sort(c.begin(),c.end()),c.resize(distance(c.begin(),unique(c.begin(),c.end()))))
#define GET(v,x) lower_bound(ALL(v),x)-v.begin()
const ll maxn=5e4+5;
const ll maxlg=__lg(maxn)+2;
const ll INF64=4e18;
const int INF=0x3f3f3f3f;
const ll MOD=1e9+7;
const ld PI=acos(-1);
const ld eps=1e-6;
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
pii arr[maxn];
const int blk=250;
#define int ll
struct bit{
    ll bit[maxn];
    void upd(int x,int v){
        while(x<maxn){
            bit[x]+=v;
            //if(bit[x]>=MOD) bit[x]-=MOD;
            x+=lowb(x);
        }
    }
    int query(int x){
        int ans=0;
        while(x){
            ans+=bit[x];
            //if(ans>=MOD) ans-=MOD;
            x-=lowb(x);
        }
        return ans;
    }
}cnt[205],sum[205],c,s;
int n;
pii ql(int l,int r,int x){
    int c=0;
    ll s=0;
    if(l/blk==r/blk){
        for(int i=l;i<=r;i++){
            if(arr[i].f<x) c++,s+=arr[i].s;
        }
        return {c,s};
    }
    for(int i=l;i<min((l/blk+1)*blk,n);i++) if(arr[i].f<x) c++,s+=arr[i].s;
    for(int i=(r/blk)*blk;i<=r;i++) if(arr[i].f<x) c++,s+=arr[i].s;
    for(int i=l/blk+1;i<r/blk;i++){
        c+=cnt[i].query(x),s+=sum[i].query(x);
    }
    return {c,s};
}
pii qm(int l,int r,int x){
    int c=0;
    ll s=0;
    if(l/blk==r/blk){
        for(int i=l;i<=r;i++){
            if(arr[i].f>x) c++,s+=arr[i].s;
        }
        return {c,s};
    }
    for(int i=l;i<min((l/blk+1)*blk,n);i++) if(arr[i].f>x) c++,s+=arr[i].s;
    for(int i=(r/blk)*blk;i<=r;i++) if(arr[i].f>x) c++,s+=arr[i].s;
    for(int i=l/blk+1;i<r/blk;i++){
        c+=cnt[i].query(n)-cnt[i].query(x),s+=sum[i].query(n)-sum[i].query(x);
    }
    return {c,s};
}
int32_t main(){
    ios::sync_with_stdio(false),cin.tie(0);
    int q;
    cin>>n>>q;
    REP(i,n) cin>>arr[i].f>>arr[i].s;
    ll ans=0;
    REP(i,n){
        ans+=1LL*(c.query(n)-c.query(arr[i].f))*arr[i].s+s.query(n)-s.query(arr[i].f);
        s.upd(arr[i].f,arr[i].s),c.upd(arr[i].f,1);
    }
    REP(i,n) cnt[i/blk].upd(arr[i].f,1),sum[i/blk].upd(arr[i].f,arr[i].s);
    while(q--){
        int a,b;
        cin>>a>>b;
        --a,--b;
        if(a>b) swap(a,b);
        auto x=ql(a+1,b-1,arr[a].f),y=qm(a+1,b-1,arr[a].f);
        ans-=1LL*x.f*arr[a].s+x.s;
        ans+=1LL*y.f*arr[a].s+y.s;
        x=ql(a,b-1,arr[b].f),y=qm(a,b-1,arr[b].f);
        ans+=1LL*x.f*arr[b].s+x.s;
        ans-=1LL*y.f*arr[b].s+y.s;
        cnt[a/blk].upd(arr[a].f,-1),sum[a/blk].upd(arr[a].f,MOD-arr[a].s);
        cnt[b/blk].upd(arr[a].f,1),sum[b/blk].upd(arr[a].f,arr[a].s);
        cnt[b/blk].upd(arr[b].f,-1),sum[b/blk].upd(arr[b].f,MOD-arr[b].s);
        cnt[a/blk].upd(arr[b].f,1),sum[a/blk].upd(arr[b].f,arr[b].s);
        swap(arr[a],arr[b]);
        cout<<(ans%MOD+MOD)%MOD<<'\n';
    }
}