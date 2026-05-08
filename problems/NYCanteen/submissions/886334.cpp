#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define fi first
#define se second
#define dd(x) cout<<#x<<" is "<<x<<endl;
#define dd2(x,y) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<endl;
typedef pair<int,int> pii;



signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int n,m; cin>>n>>m;
	pii a[n];
	for(int i=0; i<n; i++) cin>>a[i].se;
	for(int i=0; i<n; i++){
		int x; cin>>x;
		a[i].se -= x;
	}
	for(int i=0; i<n; i++) cin>>a[i].fi;
	
	sort(a,a+n);
	
	priority_queue<int> pq;
	int idx = n-1, ans = 0;
	for(int i=m; i>=1; i--){
		while(idx >= 0 and a[idx].fi >= i){
			pq.push(a[idx].se);
			idx--;
		}
		if(pq.size() and pq.top() > 0){
			ans += pq.top();
			pq.pop();
		}
	}
	
	cout<<ans;
	
	return 0;
}

