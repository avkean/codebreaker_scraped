/*input
40 1 1000000
2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2
2 2 2 2
1 40
*/
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#pragma GCC optimize("unroll-loops,no-stack-protector")
//order_of_key #of elements less than x
// find_by_order kth element
typedef long long int ll;
#define ld long double
#define pii pair<int,int>
typedef tree<pii, null_type, less<pii>, rb_tree_tag, tree_order_statistics_node_update> indexed_set;
#define f first
#define s second
#define pb push_back
#define REP(i,n) for(ll i=0;i<n;i++)
#define REP1(i,n) for(int i=1;i<=n;i++)
#define FILL(n,x) memset(n,x,sizeof(n))
#define ALL(_a) _a.begin(),_a.end()
#define sz(x) (int)x.size()
const ll maxn=2e3+5;
const ll maxlg=__lg(maxn)+2;
const ll INF64=4e18;
const int INF=0x3f3f3f3f;
const ll MOD=998244353;
const ld PI=acos(-1);
const ld eps=1e-9;
#define lowb(x) x&(-x)
#define MNTO(x,y) x=min(x,(__typeof__(x))y)
#define MXTO(x,y) x=max(x,(__typeof__(x))y)
#define SORT_UNIQUE(c) (sort(c.begin(),c.end()), c.resize(distance(c.begin(),unique(c.begin(),c.end()))))
#define GET_POS(c,x) (lower_bound(c.begin(),c.end(),x)-c.begin())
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
int arr[maxn],ans[maxn*30];
int dp[maxn][2005],rdp[maxn][2005];
int val[maxn],id[maxn*1000];
int pref[maxn];
int idx=0;
int k;
void rec(int l,int r,vector<pair<pii,int>> &qq){
    if(!sz(qq)) return;
    int mid=(l+r)/2;
    vector<int> cur;
    for(int i=mid+1;i>=l;i--) REP(j,idx) dp[i][j]=0;
    dp[mid+1][0]=1;
    for(int i=mid+1;i>l;i--){
        REP(j,idx){
            //if(!dp[i][j]) continue;
            dp[i-1][j]+=dp[i][j];
            if(dp[i-1][j]>=MOD) dp[i-1][j]-=MOD;
            if(val[j]/arr[i-1]>0){
                int z=id[val[j]/arr[i-1]];
                dp[i-1][z]+=dp[i][j];
                if(dp[i-1][z]>=MOD) dp[i-1][z]-=MOD;
            }
        }
    }
    for(int i=mid;i<=r;i++) REP(j,idx) rdp[i][j]=0;
    rdp[mid][0]++;
    for(int i=mid;i<r;i++){
        REP(j,idx){
            //if(!rdp[i][j]) continue;
            rdp[i+1][j]+=rdp[i][j];
            if(rdp[i+1][j]>=MOD) rdp[i+1][j]-=MOD;
            if(val[j]/arr[i+1]>0){
                int z=id[val[j]/arr[i+1]];
                rdp[i+1][z]+=rdp[i][j];
                if(rdp[i+1][z]>=MOD) rdp[i+1][z]-=MOD;
            }
        }
    }
    /*cout<<l<<' '<<r<<'\n';
    for(int i=l;i<=r;i++){
        REP(j,idx) cout<<dp[i][j]<<' ';
        cout<<'\n';
    }*/
    vector<pair<pii,int>> lq,rq;
    for(auto x:qq){
        if(x.f.s<mid) lq.pb(x);
        else if(x.f.f>mid) rq.pb(x);
        else{
            int l=x.f.f,r=x.f.s;
            pref[0]=dp[l][0];
            REP1(j,idx-1){
                pref[j]=pref[j-1]+dp[l][j];
                if(pref[j]>=MOD) pref[j]-=MOD;
            }
            REP(j,idx){
                ans[x.s]+=mult(pref[idx-j-1],rdp[r][j]);
                if(ans[x.s]>=MOD) ans[x.s]-=MOD;
            }
        }
    }
    if(l==r) return;
    rec(l,mid-1,lq);
    rec(mid+1,r,rq);
}
int main(){
    ios::sync_with_stdio(false),cin.tie(0);
    int n,q;
    cin>>n>>q>>k;
    int pv=-1;
    REP1(i,k){
        if((k/i)==pv) continue;
        pv=k/i;
        val[idx]=k/i;
        id[k/i]=idx;
        ++idx;
    }
    REP1(i,n) cin>>arr[i];
    vector<pair<pii,int>> v;
    REP(i,q){
        int l,r;
        cin>>l>>r;
        v.pb({{l,r},i});
    }
    rec(1,n,v);
    REP(i,q) cout<<ans[i]<<'\n';
}