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

//but l is at least 1e9, so i cant range max query using segtree
//however, is there a way to sort this so that the range max query is as efficient as possible?


void solve(){
	int n;cin>>n;
	vector<int> v;
	f(i,n){
		int temp;cin>>temp;
		v.pb(temp);
	}
	int sum = 1;
	int res = 0;
	for(int i = 1; i < n; i++){
		if(v[i] != v[i-1]){
			res += (sum * (sum + 1))/2;
			sum = 1;
		}else{
			sum += 1;
		}
	}
	if(sum > 0){
		res += (sum * (sum + 1))/2;
	}
	cout << res;
}

signed main(){
	haruka;
	solve();
}