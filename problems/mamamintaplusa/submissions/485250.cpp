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

void solve(){	
	int n,m;
	cin >> n >> m;
	int arr[n+5];
	for(int x=0;x<n;x++) cin >> arr[x];
	arr[n]=2e9;
	
	int arr2[m+5];
	for(int x=0;x<m;x++) cin >> arr2[x];
	arr2[m]=2e9;
	
	int ptr=0;
	int ptr2=0;
	for(int x=0;x<n+m-1;x++){
		cout << arr[ptr]+arr2[ptr2] << " ";
		int diff=arr[ptr+1]-arr[ptr];
		int diff2=arr2[ptr2+1]-arr2[ptr2];
		if(diff<diff2){
			ptr++;
		}
		else ptr2++;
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
