#include <bits/stdc++.h>
using namespace std;
	
#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef pair<int,pii>pi2;
 
int n;
int pos[2][2005];
int cnt[2][4005][2005];
int memo[2005][2005]; 

int dp(int a, int b){
	if(a>n) return 1e15;
	if(b>n) return 1e15;
	if(a==n&&b==n) return 0;
	if(memo[a][b]!=-1) return memo[a][b];
	int ans=1e15;
	int cost=cnt[1][pos[0][a+1]][b+1]+cnt[0][pos[0][a+1]][a+2];
	int cost2=cnt[0][pos[1][b+1]][a+1]+cnt[1][pos[1][b+1]][b+2];
	//show2(a,a,b,b);
	//show2(cost,cost,cost2,cost2);
	ans=min({ans,dp(a+1,b)+cost,dp(a,b+1)+cost2});
	//show3(a,a,b,b,ans,ans);	
	return memo[a][b]=ans;
}
 
void solve(){	
	cin >> n;
	
	char temp;
	int temp2;
	pair<char,int>arr[2*n];
	for(int x=0;x<2*n;x++){
		cin >> temp >> temp2;
		if(temp=='B'){
			pos[1][temp2]=x;
		}
		else{
			pos[0][temp2]=x;
		}
		arr[x]={temp,temp2};
	} 
	
	for(int x=0;x<2*n;x++){
		if(arr[x].first=='B'){
			for(int y=0;y<=arr[x].second;y++){
				cnt[1][x][y]++;
			}
		}
		else{
			for(int y=0;y<=arr[x].second;y++){
				cnt[0][x][y]++;
			}
		}
		
		for(int y=0;y<2005;y++){
			cnt[0][x+1][y]=cnt[0][x][y];
			cnt[1][x+1][y]=cnt[1][x][y];
		}
	}
	
	//for(int x=0;x<2*n;x++){
		//for(int y=0;y<=n;y++){
			//cout << cnt[0][x][y] << " ";
		//}
		//cout << "\n";
	//}
	
	memset(memo,-1,sizeof(memo));
	cout << dp(0,0);
	
	
}
 
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	//freopen("in.txt","r",stdin);
	while(t--){
		solve();
	}
}
