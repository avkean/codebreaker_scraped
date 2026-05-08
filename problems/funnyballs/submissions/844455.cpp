#include <bits/stdc++.h>
using namespace std;
#define int long long
bool cmp(const pair<int,int>& a, const pair<int,int>& b){
	return a.second < b.second;
}
bool cmp2(const pair<int,int>& a, const pair<int,int>& b){
	return a.first > b.first;
}
main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,k; cin>>n>>k;
	vector<pair<int,int>> v(n);
	for(int x = 0; x < n; ++x){
		int c; cin>>c;
		v[x] = {c,x};
	}
	sort(v.begin(),v.end(),cmp2);
	int s = 0;
	v.resize(k);
	sort(v.begin(),v.end(),cmp);
	vector<int> ans(k);
	for(int x = 0, y = k-1; x <= y; ++x, --y){
		ans[x*2] = v[x].second;
		s += v[x].first;
		if(x != y){
			ans[x*2+1] = v[y].second;
			s += v[y].first;
		}
	}
	
	cout<<s<<'\n';
	for(auto& c : ans)cout<<c+1<<' ';
}