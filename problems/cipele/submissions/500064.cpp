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
	int arr[n];
	for(int x=0;x<n;x++){
		cin >> arr[x];
	}
	
	int arr2[m];
	for(int x=0;x<m;x++){
		cin >> arr2[x];
	}
	
	sort(arr,arr+n);
	sort(arr2,arr2+m);
	
	int l=0;
	int r=1e9;
	int best=r;
	int mid;
	while(l<=r){
		mid=(l+r)/2;
		int ptr=0;
		int counter=0;
		for(int x=0;x<n;x++){
			while(ptr<m&&arr2[ptr]<arr[x]-mid) ptr++;
			if(ptr<m&&abs(arr2[ptr]-arr[x])<=mid){
				counter++;
				ptr++;
			}
		}
		if(counter>=min(n,m)){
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
	//freopen("in.txt","w",stdout);
	while(t--){
		solve();
	}
}
