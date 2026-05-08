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
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());

const int mod=1LL<<32;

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
		if(e[x]>e[y]) swap(x,y);
		e[x]+=e[y];
		e[y]=x;
		return 1;
	}
};

int f(unsigned long long a, int b){
	if(a==1||b==0) return 1;
	if(b==1) return a;
	__int128 hold=f((a*a)%mod,b/2);
	if(b%2) hold=(hold*a)%mod;
	return hold;
}

void solve(){	
	int n,k,p;
	cin >> n >> k >> p;
	
	pii arr[n];
	vector<pair<pii,int>>v;
	for(int x=0;x<n;x++){
		cin >> arr[x].first >> arr[x].second;
		int a=arr[x].first+arr[x].second;
		int b=arr[x].first-arr[x].second;
		v.push_back({{a,b},x});
	}
	
	sort(v.begin(),v.end());
	int ptr=0;
	
	DSU dsu;
	dsu.init(n+5);
	
	set<pair<pii,int>>se;
	
	for(int x=0;x<n;x++){
		while(v[ptr].first.first<v[x].first.first-k){
			se.erase({{v[ptr].first.second,v[ptr].first.first},v[ptr].second});
			ptr++;
		}
		
		auto it=se.lower_bound({{v[x].first.second-k,0},0});
		if(it!=se.end()){
			pair<pii,int>hold=*it;
			if(hold.first.first<=v[x].first.second+k){
				dsu.unite(v[x].second,hold.second);
			}
		}
		
		se.insert({{v[x].first.second,v[x].first.first},v[x].second});
	}
	
	ptr=n-1;
	se.clear();
	for(int x=n-1;x>=0;x--){
		while(v[ptr].first.first>v[x].first.first+k){
			se.erase({{v[ptr].first.second,v[ptr].first.first},v[ptr].second});
			ptr--;
		}
		
		auto it=se.lower_bound({{v[x].first.second-k,0},0});
		if(it!=se.end()){
			pair<pii,int>hold=*it;
			if(hold.first.first<=v[x].first.second+k){
				dsu.unite(v[x].second,hold.second);
			}
		}
		
		se.insert({{v[x].first.second,v[x].first.first},v[x].second});
	}
	
	vector<int>storage[n+5];
	for(int x=0;x<n;x++){
		storage[dsu.get(x)].push_back(x);
	}
	
	unsigned long long ans=0;
	
	for(int x=0;x<n;x++){
		int sum=0;
		//show(x,x);
		//show4(storage[x],storage[x]);
		for(auto it:storage[x]){
			sum=(sum+f(p,it))%mod;
		}
		for(auto it:storage[x]){
			unsigned long long hold=f(p,it*n);
			hold=(hold*sum)%mod;
			ans=(ans+hold)%mod;
		}
	}
	cout << ans << "\n";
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
