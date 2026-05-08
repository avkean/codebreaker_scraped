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

bool cmp(const pii a, const pii b){
	if(a.second==b.second){
		return a.first < b.first;
	}
	return a.second > b.second;
}

void solve(){	
	int n,k;
	cin >> n >> k;
	pii arr[n];
	for(int x=0;x<n;x++){
		cin >> arr[x].first >> arr[x].second;
	}
	
	sort(arr,arr+n,cmp);

	multiset<int>se;
	int temp;
	for(int x=0;x<k;x++){
		cin >> temp;
		se.insert(temp);
	}
	
	int counter=0;
	for(int x=0;x<n;x++){
		int target=arr[x].first;
		auto it=se.lower_bound(target);
		if(it==se.end()) continue;
		se.erase(it);
		counter+=arr[x].second;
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
