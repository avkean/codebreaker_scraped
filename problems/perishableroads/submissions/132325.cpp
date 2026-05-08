/*input
6
2 9 9 6 6
7 1 9 10
9 2 5
4 10
8

*/
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
//#pragma GCC target("avx2")
//order_of_key #of elements less than x
// find_by_order kth element
#define ll long long
#define ld long double
#define pii pair<int,int>
#define f first
#define s second
#define pb push_back
#define REP(i,n) for(int i=0;i<n;i++)
#define REP1(i,n) for(ll i=1;i<=n;i++)
#define FILL(n,x) memset(n,x,sizeof(n))
#define ALL(_a) _a.begin(),_a.end()
#define sz(x) (int)x.size()
#define SORT_UNIQUE(c) (sort(c.begin(),c.end()),c.resize(distance(c.begin(),unique(c.begin(),c.end()))))
const ll maxn=2e3+5;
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
int arr[maxn][maxn];
ll dist[maxn];
bool dn[maxn];
int main(){
    ios::sync_with_stdio(false),cin.tie(0);
    int n;
    cin>>n;
    REP(i,n){
        for(int j=i+1;j<n;j++) cin>>arr[i][j],arr[j][i]=arr[i][j];
    }
    int mn=INT_MAX;
    REP(i,n) REP(j,i) MNTO(mn,arr[i][j]);
    REP(i,n) REP(j,n) arr[i][j]-=mn;
    REP(i,n){
        dist[i]=INT_MAX;
        REP(j,n){
            if(i==j) continue;
            MNTO(dist[i],2*arr[i][j]);
        }
    }
    REP(i,n){
        int p=-1;
        REP(j,n){
            if(!dn[j] and (p==-1 or dist[j]<dist[p])) p=j;
        }
        dn[p]=1;
        REP(j,n){
            if(p!=j) MNTO(dist[j],dist[p]+arr[p][j]);
        }
    }
    REP(i,n) cout<<dist[i]+1LL*mn*(n-1)<<' ';
}