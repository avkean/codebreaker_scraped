#include<bits/stdc++.h>
using namespace std;

int n,k;


int main(){
	cin >> n >> k;
	pair<int,int>wj[n+5];
	vector<int>c;
	for(int i = 0;i<n;i++){
		cin >> wj[i].first;
		wj[i].second = i;
	}
	sort(wj,wj+n,greater<pair<int,int>>());
	int lastwj = INT_MAX;
	int ans = 0;
	for(int i = 0;i<n;i++){
		if(lastwj-wj[i].first >= k){
			ans++;
			c.push_back(wj[i].second);
			lastwj = wj[i].first;
		}
	}
	
	cout << ans << "\n";
	for(auto x:c){
		cout << x+1 << " ";
	}
}
