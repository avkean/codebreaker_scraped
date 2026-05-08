#include <bits/stdc++.h>
using namespace std;
	
#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef array<int,3>pi2;

int arr[1005];
vector<int>adj[1005];

int dp[1005][1005][3];
int sz[1005];
bool visited[1005];
int ans[1005];

void dfs(int index, int par){
	sz[index]=1;
	dp[index][0][0]=0;
	//show2(index,index,arr[index],arr[index]);
	dp[index][0][1]=arr[index];
	int cur=0;
	visited[index]=true;
	int nxt[1005][3];
	
	
	for(auto it:adj[index]){
		if(it==par) continue;
		
		dfs(it,index);
		sz[index]+=sz[it];
		for(int x=0;x<=sz[index];x++){
			nxt[x][0]=nxt[x][1]=nxt[x][2]=1e15;
		}
		nxt[0][0]=0;
		nxt[0][1]=arr[index];
		for(int y=cur;y>=0;y--){
			for(int i=sz[it];i>=0;i--){
				nxt[y+i][0]=min({nxt[y+i][0],dp[index][y][0]+dp[it][i][0]});
				nxt[y+i+1][0]=min({nxt[y+i+1][0],dp[index][y][0]+dp[it][i][2]});
				nxt[y+i+1][2]=min({nxt[y+i+1][2],min(dp[index][y][1],dp[index][y][2])+min(dp[it][i][1],dp[it][i][2])});
				nxt[y+i+1][1]=min({nxt[y+i+1][1],dp[index][y][1]+min(dp[it][i][1],dp[it][i][2])});
				nxt[y+i][1]=min({nxt[y+i][1],dp[index][y][1]+dp[it][i][0]});	
				nxt[y+i][2]=min({nxt[y+i][2],dp[index][y][2]+dp[it][i][0]});
			}
		}
		//show3(it,it,index,index,arr[it]+arr[index],arr[it]+arr[index]);
		cur+=sz[it];
		for(int x=0;x<=cur;x++){
			dp[index][x][0]=min(nxt[x][0],dp[index][x][0]);
			dp[index][x][1]=min(nxt[x][1],dp[index][x][1]);
			dp[index][x][2]=min(nxt[x][2],dp[index][x][2]);
		}
		//cout << index << " " << it << " index\n";
		//for(int x=0;x<=sz[index];x++){
			//cout << dp[index][x][0] << " ";
		//}
		//cout << "\n";
		//for(int x=0;x<=sz[index];x++){
			//cout << dp[index][x][1] << " ";
		//}
		//cout << "\n";
		//for(int x=0;x<=sz[index];x++){
			//cout << dp[index][x][2] << " ";
		//}
		//cout << "\n\n";
	}
	//cout << index << " index\n";
	//for(int x=0;x<=sz[index];x++){
		//cout << dp[index][x][0] << " ";
	//}
	//cout << "\n";
	//for(int x=0;x<=sz[index];x++){
		//cout << dp[index][x][1] << " ";
	//}
	//cout << "\n";
	//for(int x=0;x<=sz[index];x++){
		//cout << dp[index][x][2] << " ";
	//}
	//cout << "\n\n";
	
}

void solve(){	
	int n,m;
	cin >> n >> m;
	for(int x=1;x<=n;x++){
		cin >> arr[x];
	}
	
	int temp,temp2;
	for(int x=0;x<m;x++){
		cin >> temp >> temp2;
		adj[temp].push_back(temp2);
		adj[temp2].push_back(temp);
	}
	
	for(int x=0;x<1005;x++){
		for(int y=0;y<1005;y++){
			dp[x][y][0]=dp[x][y][1]=dp[x][y][2]=1e15;
		}
		ans[x]=1e15;
	}
	
	vector<int>rt;
	for(int x=1;x<=n;x++){
		if(!visited[x]){
			rt.push_back(x);
			dfs(x,-1);
		}
	}	

	ans[0]=0;
	int cur=0;
	for(auto index:rt){
		for(int x=cur;x>=0;x--){
			for(int i=sz[index];i>=0;i--){
				ans[x+i]=min(ans[x+i],ans[x]+dp[index][i][0]);
				ans[x+i+1]=min(ans[x+i+1],ans[x]+dp[index][i][2]);
			}
		}
		cur+=sz[index];
	}
	ans[1]=ans[0];
	
	//for(int x=0;x<=n;x++){
		//cout << ans[x] << " ";
	//}
	
	int q;
	cin >> q;
	for(int x=0;x<q;x++){
		cin >> temp;
		int l=0;
		int r=1000;
		int mid;
		int best=0;
		while(l<=r){
			mid=(l+r)/2;
			if(ans[mid]<=temp){
				best=mid;
				l=mid+1;
			}
			else r=mid-1;
		}
		if(best==1) best=0;
		cout << best << "\n";
	}
	
	
}
 
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	//freopen("in.txt","w",stdout);
	while(t--){
		solve();
	}
}
