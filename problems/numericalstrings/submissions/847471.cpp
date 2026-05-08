#include <bits/stdc++.h>
using namespace std;
bool cmp(const string& a, const string& b){
	int m = min(a.size(),b.size());
	if(a.size() > b.size()) return 1;
	else if(a.size() < b.size()) return 0;
	for(int x = 0; x < m; ++x){
		if(a[x] != b[x]) return a[x] > b[x];
	}
	return 0;
}
bool cmp2(const string& a, const string& b){
	return stoll(a+b) > stoll(b+a);
}
int32_t main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	
	int n,k; cin>>n>>k;
	vector<string> v(n);
	for(auto& c : v)cin>>c;
	sort(v.begin(),v.end(),cmp);
	v.resize(k);
	sort(v.begin(),v.end(),cmp2);
	for(auto& c : v)cout<<c;
}