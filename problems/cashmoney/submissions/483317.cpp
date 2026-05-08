#include <bits/stdc++.h>
using namespace std;
 
#define int long long
#define ld long double
#define show(x,y) cout << y << " " << #x << "\n";
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << "\n";
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << "\n"; 
#define show4(x,y) for(auto it:x) cout << it << " "; cout << #y << "\n";
typedef pair<int,int>pii;
typedef pair<int,pii>pi2;

const int mod=1e9+12;

void solve(){	
	int n;
	cin >> n;
	int arr[n];
	int minus=0;
	int add1=0;
	int counter=0;
	for(int x=0;x<n;x++){
		cin >> arr[x];
		int hold=(arr[x]*arr[x])%mod;
		minus=(minus+hold)%mod;
		
		int hold2=(hold*2*n)%mod;
		add1=(add1+hold2)%mod;
		
		counter=(counter+arr[x])%mod;
	}
	
	int ans=add1+(counter*counter*2)%mod-minus*minus;
	ans%=mod;
	ans+=mod;
	ans%=mod;
	
	cout << ans << "\n";
}
									  
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;	
	while(t--){
		solve();
	}
}
 
