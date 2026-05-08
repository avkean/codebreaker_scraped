/*input
5 3
0 1 2 3 4
1 1
2 3
1 5
*/
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
//order_of_key #of elements less than x
// find_by_order kth element
typedef long long int ll;
#pragma GCC optimize ("Ofast")
#pragma GCC target ("avx2")
#define ld long double
#define pii pair<ll,int>
typedef tree<pii, null_type, less<pii>, rb_tree_tag, tree_order_statistics_node_update> indexed_set;
#define f first
#define s second
#define pb push_back
#define REP(i,n) for(int i=0;i<n;i++)
#define REP1(i,n) for(int i=1;i<=n;i++)
#define FILL(n,x) memset(n,x,sizeof(n))
#define ALL(_a) _a.begin(),_a.end()
#define sz(x) (int)x.size()
const ll maxn=4e5+5;
const ll maxlg=__lg(maxn)+2;
const ll INF64=4e18;
const int INF=0x3f3f3f3f;
 ll MOD=998244353;
const ld PI=acos(-1);
const ld eps=1e-9;
#define lowb(x) x&(-x)
#define MNTO(x,y) x=min(x,(__typeof__(x))y)
#define MXTO(x,y) x=max(x,(__typeof__(x))y)
#define SORT_UNIQUE(c) (sort(c.begin(),c.end()), c.resize(distance(c.begin(),unique(c.begin(),c.end()))))
#define GET_POS(c,x) (lower_bound(c.begin(),c.end(),x)-c.begin())
template<typename T1,typename T2>
ostream& operator<<(ostream& out,pair<T1,T2> P){
    out<<P.f<<' '<<P.s;
    return out;
}
template<typename T>
ostream& operator<<(ostream& out,vector<T> V){
    REP(i,sz(V)) out<<V[i]<<((i!=sz(V)-1)?" ":"");
    return out;
}
int mult(ll a,ll b){
    if(a<0) a+=MOD;
    return (a*b)%MOD;
}
ll mypow(ll a,ll b){
    if(b<=0) return 1;
    ll res=1LL;
    while(b){
        if(b&1) res=mult(res,a);
        a=mult(a,a);
        b>>=1;
    }
    return res;
}
pii base[35];
int sz=0;
int pw[maxn];
void add(ll x,int p){
    REP(i,30){
        if(!(x&(1<<i))) continue;
        if(!base[i].f){
            base[i].f=x,base[i].s=p;
            return;
        }
        if(base[i].s<p) swap(p,base[i].s),swap(x,base[i].f);
        x^=base[i].f;
    }
}
pii pos[maxn][30];
int query(int z,int p){
    int cnt=0;
    REP(i,30){
        if(pos[z][i].f and pos[z][i].s>=p) ++cnt;
    }
    return cnt;
}
int32_t main(){
    ios::sync_with_stdio(false),cin.tie(0);
    int n,q;
    cin>>n>>q;
    pw[0]=1;
    REP1(i,n){
        ll x;
        cin>>x;
        add(x,i);
        REP(j,30) pos[i][j]=base[j];
        pw[i]=(pw[i-1]*2)%MOD;
    }
    while(q--){
        int l,r;
        ll x;
        cin>>l>>r;
        cout<<pw[(r-l+1)-query(r,l)]<<'\n';
    }
}