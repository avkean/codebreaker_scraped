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

const int mod=1e9+7;

void solve(){	
	int n,m,k;
	cin >> n >> m >> k;
	int arr[n]; //vilage
	vector<pair<pii,int>>v;
	for(int x=0;x<n;x++){
		cin >> arr[x];
		v.push_back({{arr[x],0},x});
	}
	
	int up[m]; //sky
	for(int x=0;x<m;x++){
		cin >> up[x];
		v.push_back({{up[x],1},x});
	}
	
	sort(v.begin(),v.end());
	
	int dp[n+5];
	int dp2[m+5];
	memset(dp,0,sizeof(dp));
	memset(dp2,0,sizeof(dp2));
	dp[0]=1;
	
	int ptr=0;
	int ptr2=0;
	int add=0;
	int add2=0;
	int minus=0;
	int minus2=0;
	
	for(auto it:v){
		int index=it.second;
		int pos=it.first.first;
		int op=it.first.second;
		if(op==1){
			//sky
			while(ptr<n&&arr[ptr]<pos-k){
				minus=(minus+dp[ptr])%mod;
				ptr++;
			}
			dp2[index]=(add-minus+mod)%mod;
			add2=(add2+dp2[index])%mod;
		}
		else{
			if(index==0){
				add=1;
				continue;
			}
			//village
			while(ptr2<m&&up[ptr2]<pos-k){
				minus2=(minus2+dp2[ptr2])%mod;
				ptr2++;
			}
			dp[index]=(add2-minus2+mod)%mod;
			add=(add+dp[index])%mod;
		}
	}
	
	for(int x=1;x<n;x++){
		cout << (dp[x])%mod << "\n";
	}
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

	


	
