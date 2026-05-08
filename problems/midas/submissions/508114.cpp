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

int l[1000005];
int r[1000005];
int d[1000005];

void solve(){
	int n;
	cin >> n;
	for(int x=1;x<=n;x++){
		cin >> l[x] >> r[x];
	}
	
	vector<vector<int>>v;
	vector<int>temp;
	int cur=1;
	while(1){
		if(r[cur]) temp.push_back(r[cur]);
		if(l[cur]) cur=l[cur];
		else break;
	}
	
	v.push_back(temp);
	int cnt=1;
	while(!v.empty()){
		vector<vector<int>>nxt;
		for(auto it:v){
			vector<int>lft;
			vector<int>rgt;
			for(auto index:it){
				d[index]=cnt;
				if(l[index]) lft.push_back(l[index]);
				if(r[index]) rgt.push_back(r[index]);
			}
			cnt++;
			if(!lft.empty()) nxt.push_back(lft);
			if(!rgt.empty()) nxt.push_back(rgt);
		}
		v=nxt;
	}
	
	int q;
	cin >> q;
	int a,b;
	for(int x=0;x<q;x++){
		cin >> a >> b;
		if(d[a]>=d[b]) cout << "TAK\n";
		else cout << "NIE\n";
	}
	
	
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
