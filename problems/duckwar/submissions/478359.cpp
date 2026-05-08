#include <bits/stdc++.h>
using namespace std;
 
#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<long long,long long>pii;
typedef array<int,5>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
#define ll __int128

void solve(){
	int t,k,u;
	cin >> t >> k >> u;
	
	int l=0;
	int r=t-1;
	int mid;
	int best=l;
	while(l<=r){
		mid=(l+r)/2;
		ll cost=mid*(k+(t-mid)*u);
		ll cost2=(mid+1)*(k+(t-mid-1)*u);
		if(cost>cost2){
			best=mid;
			r=mid-1;
		}
		else{
			best=mid;
			l=mid+1;
		}
	}
	
	ll ans=0;
	for(int x=max(0LL,best-5);x<=min(t,best+5);x++){
		ans=max(ans,(ll)x*(k+(t-x)*u));
	}
	
	ans%=(int)(1e9+7);
	int hold=ans;
	cout << hold;
}
 
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//freopen("in.txt","r",stdin);
	//cin >> t;
	while(t--){
		solve();
	}
}


