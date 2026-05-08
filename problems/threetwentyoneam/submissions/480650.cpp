#include <bits/stdc++.h>
using namespace std;
 
#define int long long 
#define ld __float128
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<long long,long long>pii;
typedef array<int,5>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());

int n;
int q;
int arr[2005];
int lft[1005][1005];
int rgt[1005][1005];
int need[1005];
int memo[1005][1005];

int dp(int index, int cur){
	if(index==q) return 0;
	if(memo[index][cur]!=-1) return memo[index][cur];
	int ans=1e15;
	int l=lft[need[index]][cur];
	int r=rgt[need[index]][cur];
	//show2(index,index,cur,cur);
	//show2(l,l,r,r);
	ans=min(ans,dp(index+1,l)+min(abs(cur-l),n-abs(cur-l)));
	ans=min(ans,dp(index+1,r)+min(abs(cur-r),n-abs(cur-r)));
	return memo[index][cur]=ans;
}

void solve(){	
	cin >> n;
	for(int x=0;x<n;x++){
		cin >> arr[x];
		arr[n+x]=arr[x];
	}
	
	for(int x=1;x<=1000;x++){
		//compute left
		int last=-1;
		for(int y=0;y<2*n;y++){
			if(arr[y%n]==x) last=y;
			if(last!=-1){
				lft[x][y%n]=last%n;
			}
		}
		
		//compute right
		last=-1;
		for(int y=2*n-1;y>=0;y--){
			if(arr[y%n]==x) last=y;
			if(last!=-1){
				rgt[x][y%n]=last%n;
			}
		}
	}
	
	cin >> q;
	
	for(int x=0;x<q;x++){
		cin >> need[x];
	}
	
	memset(memo,-1,sizeof(memo));
	int ans=1e15;
	for(int x=0;x<n;x++){
		ans=min(ans,dp(0,x));
		//show(ans,ans);
	}
	cout << ans;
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


