#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ii pair<int,int>
#define fi first
#define se second

#define puf push_front
#define pof pop_front
#define pub push_back
#define pob pop_back
#define lb lower_bound
#define ub upper_bound

#define rep(x,s,e) for (int x=(s)-((s)>(e));x!=(e)-((s)>(e));((s)<(e))?x++:x--)
#define all(x) (x).begin(),(x).end()
#define sz(x) (int) (x).size()

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

int n;
int arr[2005][2005];
int brr[2005][2005];

int w[2005];
bool proc[2005];

signed main(){
	cin.tie(0);
	cout.tie(0);
	cin.sync_with_stdio(false);
	
	cin>>n;
	rep(x,1,n+1) rep(y,x+1,n+1){
		cin>>arr[x][y];
		arr[y][x]=arr[x][y];
	}
	
	ii idx={1,2};
	rep(x,1,n+1) rep(y,x+1,n+1){
		if (arr[x][y]<arr[idx.fi][idx.se]) idx={x,y};
	}
	
	int mn=arr[idx.fi][idx.se];
	
	rep(x,1,n+1) rep(y,1,n+1) brr[x][y]=1e18;
	rep(y,1,n+1){
		int s=1e18;
		rep(x,1,n+1) if (x!=y) s=min(s,arr[x][y]);
		rep(x,1,n+1) if (x!=y) brr[x][y]=min(brr[x][y],2*(s-mn));
	}
	rep(x,1,n+1) rep(y,1,n+1) if (x!=y){
		brr[x][y]=min(brr[x][y],arr[x][y]-mn);
	}
	
	rep(x,1,n+1) w[x]=1e18;
	w[idx.fi]=w[idx.se]=0;
	
	rep(zzz,1,n+1){
		int idx=-1;
		rep(x,1,n+1) if (!proc[x]){
			if (idx==-1 || w[idx]>w[x]) idx=x;
		}
		
		proc[idx]=true;
		rep(x,1,n+1) w[x]=min(w[x],w[idx]+brr[idx][x]);
	}
	
	rep(x,1,n+1) cout<<w[x]+(n-1)*mn<<endl;
}
