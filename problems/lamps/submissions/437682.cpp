#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//typedef pair<pii,int>pi2;
typedef array<int,4>pi2;

struct DSU{
	vector<int>e;
	vector<int>sz;
	
	void init(int n){
		e=vector<int>(n,-1);
		sz=vector<int>(n,0);
	}
	
	int get(int x){return e[x]<0?x:e[x]=get(e[x]);}
	
	bool sameSet(int x, int y){return get(x)==get(y);}
	
	bool unite(int x, int y){
		x=get(x); y=get(y);
		if(x==y) return 0;
		if(sz[x]<sz[y]) swap(x,y);
		e[x]+=e[y];
		e[y]=x;
		sz[x]+=sz[y];
		return 1;
	}
};

void solve(){
	int n,k;
	cin >> k >> n;
	string s;
	cin >> s;
	DSU dsu;
	dsu.init(2*n+5);
	for(int x=1;x<=n;x++){
		dsu.sz[x]=1;
	}
	
	int m;
	int temp,temp2;
	int counter=0;
	bool amos=true;
	for(int x=0;x<k;x++){
		cin >> m;
		//show(m,m);
		if(m==1){
			cin >> temp;
			int mini=INT_MAX;
			if(!dsu.sameSet(temp,2*n+1)) mini=min(mini,dsu.sz[dsu.get(temp)]);
			if(!dsu.sameSet(temp+n,2*n+1)) mini=min(mini,dsu.sz[dsu.get(temp+n)]);
			bool check=false;
			if(s[x]=='0'){
				check|=dsu.unite(temp+n,2*n+1);
			}
			else{
				check|=dsu.unite(temp,2*n+1);
			}
			if(check)counter-=mini;
			int add=INT_MAX;
			if(dsu.sameSet(temp,temp+n)) amos=false;
			if(dsu.sameSet(temp,2*n+1)&&dsu.sameSet(temp+n,2*n+1)) amos=false;
			if(!dsu.sameSet(temp,2*n+1)) add=min(add,dsu.sz[dsu.get(temp)]);
			if(!dsu.sameSet(temp+n,2*n+1)) add=min(add,dsu.sz[dsu.get(temp+n)]);
			if(check)counter+=add;
		}
		else if(m==2){
			cin >> temp >> temp2;
			int mini=INT_MAX;
			if(!dsu.sameSet(temp,2*n+1)) mini=min(mini,dsu.sz[dsu.get(temp)]);
			if(!dsu.sameSet(temp+n,2*n+1)) mini=min(mini,dsu.sz[dsu.get(temp+n)]);
			int hold=mini;
			
			mini=INT_MAX;
			if(!dsu.sameSet(temp2,2*n+1)) mini=min(mini,dsu.sz[dsu.get(temp2)]);
			if(!dsu.sameSet(temp2+n,2*n+1)) mini=min(mini,dsu.sz[dsu.get(temp2+n)]);
			bool check=false;
			if(s[x]=='0'){
				check|=dsu.unite(temp,temp2+n);
				check|=dsu.unite(temp+n,temp2);
			}
			else{
				check|=dsu.unite(temp,temp2);
				check|=dsu.unite(temp+n,temp2+n);
			}
			
			if(check)counter-=mini;
			if(check)counter-=hold;
			int add=INT_MAX;
			if(dsu.sameSet(temp,temp+n)||dsu.sameSet(temp2,temp2+n)) amos=false;
			if(dsu.sameSet(temp,2*n+1)&&dsu.sameSet(temp+n,2*n+1)) amos=false;
			if(!dsu.sameSet(temp,2*n+1)) add=min(add,dsu.sz[dsu.get(temp)]);
			if(!dsu.sameSet(temp+n,2*n+1)) add=min(add,dsu.sz[dsu.get(temp+n)]);
			if(check)counter+=add;
		}
		else{
			if(s[x]=='0')amos=false;
		}
		
		if(!amos) cout << -1 << "\n";
		else cout << counter << "\n";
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
