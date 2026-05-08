#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ii pair<int,int>
#define fi first
#define se second

#define puf push_front
#define pof pop_front
#define pub push_back
#define pob pop_back
#define lb lower_bound
#define ub upper_bound

#define rep(x,s,e) for (int x=(s)-((s)>(e));x!=(e)-((s)>(e));((s)<(e))?x++:x--)
#define all(x) (x).begin(),(x).end()
#define sz(x) (int) (x).size()

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

const int INF=1e18+100;

int n,m;

int memo[2005][2005];
int dp(int i,int j){
	if (j<0) return 0;
	if (i==0) return j==0;
	if (memo[i][j]!=-1) return memo[i][j];
	
	return memo[i][j]=min(dp(i-1,j+1)+dp(i-1,j-1),INF);
}

signed main(){
	cin.tie(0);
	cout.tie(0);
	cin.sync_with_stdio(false);
	
	cin>>n>>m;
	
	memset(memo,-1,sizeof(memo));
	
	m--;
	string s;
	int curr=0;
	
	rep(x,0,n){
		if (m>=dp(n-x-1,curr+1)){
			m-=dp(n-x-1,curr+1);
			s+=')';
			curr--;
		}
		else{
			s+='(';
			curr++;
		}
	}
	
	cout<<s<<endl;
}
