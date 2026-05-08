/*input
100 1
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
const ll maxn=4e6+5;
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
const int b=1e7;
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
__gnu_pbds::gp_hash_table<ll,vector<int>,custom_hash> mp[10][2];
int inc[b];
vector<int> v;
void solve(){
    REP(i,10) REP(j,2) mp[i][j].clear();
    ll n,k;
    cin>>n>>k;
    for(int x:v){
        if(x%n==0){
            --k;
            if(!k){
                cout<<x<<'\n';
                return;
            }
        }
        if(x>=(b/100)){
            mp[x/(b/10)][inc[x]==1][x%n].pb(x);
        }
    }
    for(int x:v){
        ll need=(n-1LL*x*b%n)%n;
        int l=0,r=9;
        if(x>=10){
            if((x%10)>((x/10)%10)) r=(x%10)-1;
            else l=(x%10)+1;
        }
        for(int j=l;j<=r;j++){
            int t=(j>(x%10));
            if(x==j or mp[j][t].find(need)==mp[j][t].end()) continue;
            int cnt=sz(mp[j][t][need]);
            if(cnt>=k){
                cout<<mp[j][t][need][k-1]+1LL*x*b<<'\n';
                return;
            }
            k-=cnt;
        }
    }
    cout<<"-1\n";
}
int main(){
    ios::sync_with_stdio(false),cin.tie(0);
    REP1(i,b-1){
        int y=(i%10),x=(i/10)%10;
        if(x==y) continue;
        int z=1;
        if(x>y) z=-1;
        if(i<100) inc[i]=z;
        else if(inc[i/10]==-z) inc[i]=z;
        if(inc[i]) v.pb(i);
    }
    solve();
}