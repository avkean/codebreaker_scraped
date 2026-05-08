#include <bits/stdc++.h>

using namespace std;

#define int long long
#define pb push_back
#define elif else if
#define double long double
#define haruka ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pqa priority_queue<int, vector<int>,greater<int> >
#define f(i,n) for(int i = 0; i < n;i++)
#define endl "\n"
#define sz(x) ((int)x.size())
#define all(v) (v).begin(),(v).end()
#define pi pair<int,int>
#define mem(v,x) memset(v,(long long)(x), sizeof(v))

void solve(){
	int n,k;cin>>n>>k;
	multiset<int> v;
	int res = 0;
	f(i,n){
		int temp;cin>>temp;
		res += temp/k;
		v.insert(temp%k);
	}
	//i need to make it so that the most amount of pairs ri and rj are >= k
	//so how do i maximise those pairs
	//lower_bound on k-ri in multiset, and take that. If there is no thing that is acceptable or set size == 1, break and return
	
	while(sz(v) > 1){
		int cur = *v.begin();
		v.erase(v.begin());
		auto it = v.lower_bound(k - cur);
		if(it != v.end()){
			v.erase(it);
			res += 1;
		}
	}
	cout << res;
	
	
}

signed main(){
	haruka;
	solve();
}
