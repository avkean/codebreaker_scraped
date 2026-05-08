#include <bits/stdc++.h>

using namespace std;

#define int long long
#define pb push_back
#define elif else if
#define haruka ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pqa priority_queue<int, vector<int>,greater<int> >
#define f(i,n) for(int i = 0; i < n;i++)
#define endl "\n"
#define sz(x) ((int)x.size())
#define all(v) (v).begin(),(v).end()
#define pi pair<int,int>
#define mem(v,x) memset(v,(long long)(x), sizeof(v))

vector<int> a,b;

bool comp(int i, int j){
	return a[i]*b[j] + b[i] < a[j]*b[i] + b[j];
}

void solve(){
	int n,k;cin>>n>>k;
	f(i,n){
		int ai,bi;cin>>ai>>bi;
		a.pb(ai);b.pb(bi);
	}
	vector<int> v;
	f(i,n) v.pb(i);
	sort(all(v),comp);
	int dp[k+5]; 
	//i need a true 0-1 knapsack
	//dp[w], for a weigh1w, is the maximum amount when i use w elements
	//for the first w elements,
	f(i,k+6){
		dp[i] = 0;
	}
	f(i,n){
		for(int j = min(k,i+1); j >= 1; j--){
			if(j == 1){
				dp[j] = max(dp[j],(a[v[i]] + b[v[i]]));
			}else{
				dp[j] = max(dp[j],a[v[i]]*dp[j-1] + b[v[i]]);//take j-1
			}
		}
	}
	cout << dp[k];
}

signed main(){
	haruka;
	solve();
}
