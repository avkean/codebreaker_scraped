/*input

1
11
0
-3
-1
-5
-9
-1
-1
4
-5
7
-1

*/
#include<bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree<long long,null_type,less_equal<long long>,rb_tree_tag,tree_order_statistics_node_update> indexed_set;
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
const ll maxn=2e5+5;
const ll maxlg=__lg(maxn)+2;
const ll INF64=9e18;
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
    REP(i,sz(V)) out<<V[i]<<((i!=sz(V)-1)?" ":"");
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
vector<pii> ord={{1,-1},{1,0},{0,-1},{2,-1},{1,-2},{2,-2}};
int mp[5];
inline ll solve(const vector<int> &v){
    vector<int> pos,neg;
    deque<int> md;
    for(int x:v){
        if(x<-2){
            neg.pb(x);
        }
        else if(x>2) pos.pb(x);
        else{
            md.pb(x);
        }
    }
    sort(ALL(neg)),sort(ALL(pos)),sort(ALL(md));
    ll ans=0;
    reverse(ALL(pos));
    REP(i,sz(neg)/2){
        ans+=1LL*neg[i*2]*neg[i*2+1];
    }
    REP(i,sz(pos)/2) ans+=1LL*pos[i*2]*pos[i*2+1];
    if(sz(neg)%2){
        if(sz(md) and md[0]==-2){
            md.pop_front();
            ans+=-2*neg.back();
        }
        else{
            md.push_front(neg.back());
        }
    }
    if(sz(pos)%2){
        if(sz(md) and md.back()==2){
            md.pop_back();
            ans+=2*pos.back();
        }
        else{
            md.pb(pos.back());
        }    
    }
    /*
    map<int,int> mp;
    for(int x:md){
        mp[x]++;
    }
    for(auto x:ord){
        int op=min(mp[x.f],mp[x.s]);
        ans+=(x.f-x.s)*op;
        mp[x.f]-=op;
        mp[x.s]-=op;
    }
    md.clear();
    for(auto x:mp){
        REP(j,x.s) md.pb(x.f); 
    }*/
    REP(i,5) mp[i]=0;
    vector<int> tmm;
    for(int x:md){
        if(x>2 or x<-2){
            tmm.pb(x);
            continue;
        }
        mp[x+2]++;
    }
    md.clear();
    for(auto x:ord){
        int op=min(mp[x.f+2],mp[x.s+2]);
        ans+=(x.f-x.s)*op;
        mp[x.f+2]-=op;
        mp[x.s+2]-=op;
    }
    for(int x:tmm) if(x<0){
        if(mp[3]) ans+=1-x,mp[3]--;
        else md.pb(x);
    }
    int poo=-1;
    for(int x:tmm) if(x>0){
        if(mp[1]) ans+=x+1,mp[1]--;
        else poo=x;
    }
    REP(i,5){
        REP(j,mp[i]){
            md.pb(i-2);
        }
    }
    if(poo!=-1) md.pb(poo);
    if(sz(md)){
        //cout<<md<<'\n';
        //assert(((md.back()<=0) and (md[0]<=0)) or ((md.back()>=0) and (md[0]>=0)));
        while(sz(md)>1 and md.back()>0 and md[0]<0){
            ans+=md.back()-md[0];
            md.pop_back();
            md.pop_front();
        }
        if(sz(md) and md[0]<0){
            reverse(ALL(md));
        }
        while(sz(md)>1){
            int a=md.back();
            md.pop_back();
            int b=md.back();
            md.pop_back();
            ans+=max({a*b,a-b,b-a});
        }
    }
    return ans;
}
ll arr[10];
ll dp[2000];
void sl(){
    int n;
    cin>>n;
    /*
    if(n<=5){
            REP(i,n) cin>>arr[i];
    REP(i,(1<<n)) dp[i]=0;
    REP(i,(1<<n)){
        vector<int> v;
        REP(j,n) if(i&(1<<j)) v.pb(j);
        REP(a,sz(v)){
            REP(b,a){
                int x=v[a],y=v[b];
                MXTO(dp[i],dp[i^(1<<x)^(1<<y)]+max({arr[x]-arr[y],arr[y]-arr[x],arr[x]*arr[y]}));
            }
        }
    }
    cout<<dp[(1<<n)-1]<<'\n';
    return;
    }*/
    vector<int> v;
    int mn=INF,mx=-INF;
    REP(i,n){
        int x;
        cin>>x;
        v.pb(x);
        if(x<0) MXTO(mx,x);
        if(x>0) MNTO(mn,x);
    }
    ll ans=solve(v);
    if(n%2){
        for(int z:{mx,mn,0}){
            vector<int> nw;
            bool d=0;
            for(int a:v){
                if(a==z and !d){
                    d=1;
                    continue;
                }
                nw.pb(a);
            }
            MXTO(ans,solve(nw));
        }
    }
 
    cout<<ans<<'\n';
}
int main(){
    ios::sync_with_stdio(false),cin.tie(0);
    int t;
    cin>>t;
    while(t--) sl();
}

