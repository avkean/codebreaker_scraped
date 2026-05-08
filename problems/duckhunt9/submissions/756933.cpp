#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int SQUIRT = 300;
int main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	int n, q, b;
	cin >> n >> q;
	b = (n - 1) / SQUIRT + 1;
	vector<int> v(n);
	vector<pair<ll,ll>> cur(n);
	vector<vector<ll>> pts(b);
	vector<vector<ll>> vals(b);
	for(int i=0;i<n;i++)
		cin >> v[i];
	auto build = [&n,&v,&cur,&pts,&vals](int block) {
		vals[block].clear();
		pts[block].clear();
		vals[block].push_back(0);
		for(int i=min((block+1)*SQUIRT,n);--i>=block*SQUIRT;) {
			if(i+1==min((block+1)*SQUIRT,n))
				cur[i] = {v[i], v[i]};
			else
				cur[i] = {max(cur[i+1].first,0LL)+v[i],cur[i+1].second+v[i]};
			vals[block][0] += cur[i].first;
			pts[block].push_back(cur[i].first-cur[i].second);
		}
		for(int i=1;i<(int)pts[block].size();i++)
			vals[block].push_back((pts[block][i]-pts[block][i-1])*i+vals[block].back());
	};
	auto comp = [&b,&cur,&pts,&vals]() {
		ll curVal=0, tot=0;
		for(int i=b;i--;) {
			if(curVal < pts[i][0])
				tot += vals[i][0];
			else {
				auto it = upper_bound(pts[i].begin(),pts[i].end(),curVal)-pts[i].begin()-1;
				tot += vals[i][it] + (it + 1) * (curVal-pts[i][it]);
			}
			curVal = max(cur[i*SQUIRT].first,cur[i*SQUIRT].second+curVal);
		}
		return tot;
	};
	for(int i=0;i<b;i++)
		build(i);
	cout << comp() << "\n";
	while(q--) {
		int a, b;
		cin >> a >> b;
		v[a-1] = b;
		build((a-1)/SQUIRT);
		cout << comp() << "\n";
	}
}