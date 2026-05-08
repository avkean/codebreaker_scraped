#include <bits/stdc++.h>
using namespace std;
int32_t main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int n;
    cin >> n;
    int arr[n];
    for(int i=0; i<n; i++) cin >> arr[i];
    vector<pair<int,int> > one;
    vector<pair<int,int> > two;
    int p1=n;
    vector<pair<int,int> > ans;
    for(int i=n-1; i>=0; i--){
		if(arr[i]==0) continue;
		else if(arr[i]==1){
			if(p1==0){
				cout << -1;
				return 0;
			}
			ans.push_back({p1,i+1});
			one.push_back({p1,i});
			p1--;
		}
		else if(arr[i]==2){
			if(one.empty()){
				cout << -1;
				return 0;
			}
			int x=one.back().first;
			one.pop_back();
			ans.push_back({x,i+1});
			two.push_back({x,i});
		}
		else{
			if(p1==0){
				cout << -1;
				return 0;
			}
			if(!two.empty()){
				pair<int,int> x=two.back();
				two.pop_back();
				ans.push_back({p1,i+1});
				ans.push_back({p1,x.second+1});
				two.push_back({p1,i});
			}
			else if(!one.empty()){
				int x=one.back().second;
				one.pop_back();
				ans.push_back({p1,i+1});
				ans.push_back({p1,x+1});
				two.push_back({p1,i});
			}
			else{
				cout << -1;
				return 0;
			}
			p1--;
		}
	}
	cout << ans.size() << '\n';
	for(auto i:ans) cout << i.first << ' ' << i.second << '\n';
}
