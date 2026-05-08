#include <bits/stdc++.h>
using namespace std;

//#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//typedef pair<pii,int>pi2;
typedef array<int,4>pi2;

void solve(){
	int n,k;
	cin >> n >> k;
	vector<int>arr(n);
	for(int x=0;x<n;x++){
		cin >> arr[x];
	}
	sort(arr.begin(),arr.end(),greater<int>());
	
	int temp,temp2;
	for(int x=0;x<k;x++){
		cin >> temp2 >> temp;
		vector<int>nxt;
		int ptr=0;
		int ptr2=temp;
		while(ptr<temp&&ptr2<n){
			if(arr[ptr]-temp2>=arr[ptr2]){
				nxt.push_back(arr[ptr]-temp2);
				ptr++;
			}
			else{
				nxt.push_back(arr[ptr2]);
				ptr2++;
			}
		}
		while(ptr<temp){
			nxt.push_back(arr[ptr]-temp2);
			ptr++;
		}
		while(ptr2<n){
			nxt.push_back(arr[ptr2]);
			ptr2++;
		}
		arr=nxt;
	}
	for(auto it:arr){
		cout << it << " ";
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
