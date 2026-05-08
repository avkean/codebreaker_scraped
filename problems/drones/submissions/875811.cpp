#include <bits/stdc++.h>
using namespace std;
#define int long long

bool visited[200005];

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	memset(visited,0,sizeof(visited));
	int n,d; cin >> n >> d;
	vector<vector<int>> al(n+1);
	set<pair<int,int>> path;
	int c;
	for (int i = 0; i < d; i++) {
		cin >> c;
		int a,b; cin >> a; int beg = a;
		for (int j = 1; j < c; j++) {
			cin >> b;
			path.insert({b,a});
			a = b;
		}
		path.insert({beg,a});
	}
	auto it = path.begin();
	for (int i = 0; i < (int)path.size(); i++) {
		if (path.find({(*it).second,(*it).first}) == path.end()) {
			al[(*it).first].push_back((*it).second);
		}
		it++;
	}
	queue<int> q; q.push(n); visited[n] = true;
	while (!q.empty()) {
		int cur = q.front(); q.pop();
		for (int i = 0; i < (int)al[cur].size(); i++) {
			if (!visited[al[cur][i]]) {
				visited[al[cur][i]] = true;
				q.push(al[cur][i]);
			}
		}
	}
	for (int i = 1; i < n+1; i++) {
		if (visited[i]) {
			cout << 1 << ' ';
		} else {
			cout << 0 << ' ';
		}
	}
} 