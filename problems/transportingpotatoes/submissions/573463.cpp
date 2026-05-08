#include <bits/stdc++.h>
using namespace std;
 
//#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef pair<int,pii>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());

int n,m,k;

inline int f(const int &a, const int &b){
	return (a)*(m+1)+b;
}

void solve(){	
	cin >> n >> m >> k;
	
	short arr[n][m];
	for(int x=0;x<n;x++){
		for(int y=0;y<m;y++){
			cin >> arr[x][y];
		}
	}
	
	const int maxn=(n+1)*(m+1)+10;
	
	string s[n];
	for(int x=0;x<n;x++){
		cin >> s[x];
	}
	
	int a,b;
	cin >> a >> b;
	a--; b--;
	int dist[maxn];
	memset(dist,-1,sizeof(dist));
	dist[f(a,b)]=0;
	queue<int>blk[3];
	int sz=3;
	int counter=1;
	blk[0].push(f(a,b));
	int offset=0;
	
	while(counter){
		while(blk[offset%sz].empty()){
			offset++;
		}
		
		int cur=blk[offset%sz].front();
		blk[offset%sz].pop();
		int index=cur;
		int d=dist[index];
		if(dist[index]!=d) continue;
		
		pii take={index/(m+1),index%(m+1)};
		for(int i=-1;i<=0;i++){
			for(int j=-1;j<=0;j++){
				if(i+take.first<0||j+take.second<0||i+take.first>=n||j+take.second>=m) continue;
				int nx;
				if(i==0&&j==0) nx=f(take.first+1,take.second+1);
				if(i==0&&j==-1) nx=f(take.first+1,take.second-1);
				if(i==-1&&j==0) nx=f(take.first-1,take.second+1);
				if(i==-1&&j==-1) nx=f(take.first-1,take.second-1);
				int nd=d;
				if(i==0&&j==0&&s[take.first][take.second]=='/') nd+=arr[take.first][take.second];
				if(i==0&&j==-1&&s[take.first][take.second-1]=='\\') nd+=arr[take.first][take.second-1];
				if(i==-1&&j==0&&s[take.first-1][take.second]=='\\') nd+=arr[take.first-1][take.second];
				if(i==-1&&j==-1&&s[take.first-1][take.second-1]=='/') nd+=arr[take.first-1][take.second-1];
				if(dist[nx]!=-1&&dist[nx]<=nd) continue;
				dist[nx]=nd;
				blk[nd%sz].push(nx);
				counter++;
			}
		}
		counter--;
	}
	
	for(int x=0;x<=n;x++){
		for(int y=0;y<=m;y++){
			cout << dist[f(x,y)] << " ";
		}
		cout << "\n";
	}
}

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	//freopen("in.txt","r",stdin);
	//freopen("in.txt","w",stdout);
	int t=1;
	//cin >> t;	
	while(t--){
		solve(); 
	}
}
