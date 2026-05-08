#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef pair<ld,ld>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
int ran(int index){return rng()%index;}

void solve(){
	int n,m,k;
	cin >> n >> m >> k;
	int arr[n];
	for(int x=0;x<n;x++){
		cin >> arr[x];
	}
	
	map<int,int>mp;
	int counter=0; //number of possible subarray
	int uni=0; //number of unique element
	int l=0; //current max left
	
	for(int r=0;r<n;r++){
		if(mp[arr[r]]==0) uni++;
		mp[arr[r]]++;
		
		//check whether we need to change the maxleft
		while(uni>=m){
			//try to shrink it
			mp[arr[l]]--;
			if(mp[arr[l]]==0) uni--;
			if(uni<m){
				//undo operation
				if(mp[arr[l]]==0) uni++;
				mp[arr[l]]++;
				break;
			}
			else{
				l++;
			}
		}
	
		//now we have max left, r
		int len=r-l+1;
		if(uni>=m)counter+=max(0LL,l-max((r-k+1),0LL)+1);	
		//cout << uni << " ";
		//cout << r << " " << counter << "\n";
	}
	cout << counter;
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


