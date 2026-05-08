#include<bits/stdc++.h>
using namespace std;
 
typedef long long ll;

#define fi first
#define se second
#define pii pair<int,int>
#define pll pair<long long,long long>
#define pb push_back
#define debug(x) cerr<<#x<<"="<<x<<endl
#define pq priority_queue
#define inf 1ll<<60
#define rep(i,a,b) for (ll i=a;i<(b);i++)
#define MP make_pair
#define SZ(x) (int(x.size()))
#define mod 1000000007
#define ALL(x) x.begin(),x.end()
#define endl "\n"
void inc(ll &a,ll b) {a=(a+b)%mod;}
void dec(ll &a,ll b) {a=(a-b+mod)%mod;}
int lowbit(ll x) {return x&(-x);}

//https://codeforces.com/blog/entry/103222

const ll maxn = 1e5+5;
ll a[maxn],b[maxn];
ll n,m;
vector<ll>combine(vector<ll>a,vector<ll>b){
    ll p=0,pp=0;
    vector<ll>ret;
    while(p<SZ(a) and pp<SZ(b)){
        if(a[p]<b[pp]){
            ret.pb(a[p]);p++;
        }else{
            ret.pb(b[pp]);pp++;
        }
    }
    if(pp==SZ(b)){
        rep(i,p,SZ(a))ret.pb(a[i]);
    }else{
        rep(i,pp,SZ(b))ret.pb(b[i]);
    }
    return ret;
}

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m;
	rep(i,0,n)cin>>a[i];
	rep(i,0,m)cin>>b[i];
	vector<ll>slopes_a,slopes_b,slopes;
	rep(i,1,n)slopes_a.pb(a[i]-a[i-1]);
	rep(i,1,m)slopes_b.pb(b[i]-b[i-1]);
	//the 2 slopes for the 2 arrays are all increasing 
	slopes=combine(slopes_a,slopes_b);
	ll ans=a[0]+b[0];
	cout<<ans<<" ";
	for(auto x:slopes){
		ans+=x;
		cout<<ans<<" ";
	}
	return 0;
}

