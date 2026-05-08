#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef array<int,4>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());	

void solve(){
	int n;
	string s;
	cin >> n >> s;
	int arr[n];
	for(int x=0;x<n;x++){
		cin >> arr[x];
	}
	
	int l=0;
	int r=2e9;
	int mid;
	int best=r;
	while(l<=r){
		mid=(l+r)/2;
		pii cur={arr[0]-mid,arr[0]+mid};
		bool amos=true;
		for(int x=0;x<n-1;x++){
			pii hold={arr[x+1]-mid,arr[x+1]+mid};
			if(s[x]=='>'){
				if(hold.first>=cur.second){
					amos=false;
					break;
				}
				cur={hold.first,min(cur.second-1,hold.second)};
			}
			else{
				if(hold.second<=cur.first){
					amos=false;
					break;
				}
				cur={max(cur.first+1,hold.first),hold.second};
			}
		}
		
		if(amos){
			best=mid;
			r=mid-1;
		}	
		else l=mid+1;
	}
	cout << best;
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
