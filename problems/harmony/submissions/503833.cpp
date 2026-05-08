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

struct DSU{
	vector<int>e;
	void init(int n){
		e=vector<int>(n,-1);
	}
	
	int get(int x){
		return e[x]<0?x:e[x]=get(e[x]);
	}
	
	bool unite(int x, int y){
		x=get(x); y=get(y);
		if(x==y) return 0;
		if(x<y) swap(x,y);
		e[x]+=e[y];
		e[y]=x;
		return 1;
	}
};

void solve(){	
	int n,k;
	cin >> n >> k;
	
	DSU dsu;
	dsu.init(n+5);
	int temp,temp2;
	for(int x=0;x<k;x++){
		cin >> temp >> temp2;
		dsu.unite(temp,temp2);
	}
	
	int counter=0;
	for(int x=1;x<=n;x++){
		int hold=dsu.get(x);
		for(int y=x+1;y<=hold;y++){
			if(dsu.get(y)!=dsu.get(y-1)){
				counter++;
				dsu.unite(y,hold);
			}
		}
		x=hold;
	}
	cout << counter;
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
