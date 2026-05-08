#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/rope>
using namespace std;
using namespace __gnu_pbds;
using namespace __gnu_cxx;
#define ll long long
#define ii pair<ll,ll>
#define iii pair<ii,ll>
#define fi first
#define se second
#define endl '\n'
#define debug(x) cout << #x << " is " << x << endl;

#define rep(x,start,end) for(auto x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

ll MAX(ll a){return a;}
ll MIN(ll a){return a;}
template<typename... Args>
ll MAX(ll a,Args... args){return max(a,MAX(args...));}
template<typename... Args>
ll MIN(ll a,Args... args){return min(a,MIN(args...));}

#define indexed_set tree<ll,null_type,less<ll>,rb_tree_tag,tree_order_statistics_node_update>

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

const int MOD=1000000007;

ll fix(ll i){
	while (i<0) i+=MOD;
	while (MOD<=i) i-=MOD;
	
	return i;
}

int n;
ll memo[100005][500];

ll dp(int i,int prev){
	if (i==n && prev==1) return 1;
	if (i>=n || prev>=500) return 0;
	if (memo[i][prev]!=-1) return memo[i][prev];
	
	ll res;
	
	if (prev==1){
		res=fix(2*(dp(i,2)-dp(i+1,1)));
	}
	else if (prev==2){
		res=fix(2*dp(i+1,1)+dp(i,3));
	}
	else{
		res=fix(dp(i+prev-1,prev-1)+dp(i,prev+1));
	}
	
	//cout<<i<<" "<<prev<<" "<<res<<endl;
	return memo[i][prev]=res;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	
	cin>>n;
	memo[n][1]=1;
	
	rep(x,n,0){
		rep(y,500,1){
			if (y==1) memo[x][y]=fix(2*(memo[x][2]-memo[x+1][1]));
			else if (y==2) memo[x][y]=fix(2*memo[x+1][1]+memo[x][3]);
			else{
				ll res=0;
				
				if (x+y-1<=n) res+=memo[x+y-1][y-1];
				if (y+1<500) res+=memo[x][y+1];
				memo[x][y]=fix(res);
			}
		}
	}
	
	cout<<(memo[0][1]*3*500000004)%MOD<<endl;
}