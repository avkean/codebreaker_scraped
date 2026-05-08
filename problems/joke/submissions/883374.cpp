#include <bits/stdc++.h>
using namespace std;
#define int long long

int tim[1000005];

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	memset(tim,-1,sizeof(tim));
	int n,m,qq; cin >> n >> m >> qq;
	queue<pair<int,int>> q; int a;
	vector<vector<int>> al(n+1);
	for (int i = 1; i < n+1; i++) {
		cin >> a;
		if (a == 1) {
			tim[i] = 0;
			q.push({i,1});
		}
	}
	int d4,d5;
	for (int i = 0; i < m; i++) {
		cin >> d4 >> d5;
		al[d4].push_back(d5);
		al[d5].push_back(d4);
	}
	vector<pair<int,int>> st; int d1,d2,d3;
	for (int i = 0; i < qq; i++) {
		cin >> d1 >> d2 >> d3;
		st.push_back({d3,d2});
	}
	sort(st.begin(),st.end());
	queue<pair<int,int>> stq;
	for (int i = 0; i < qq; i++) {
		stq.push(st[i]);
	}
	int nextspon = LLONG_MAX;
	if (!stq.empty()) {
		nextspon = stq.front().first;
	}
	loop:
	while (!q.empty()) {
		int f = q.front().first; int t = q.front().second; q.pop();
		while (t == nextspon && !stq.empty()) {
			int sp = stq.front().second;
			if (tim[sp] == -1) {
				tim[sp] = t;
				q.push({sp,t+1});
			}
			stq.pop(); 
			if (!stq.empty()) {
				nextspon = stq.front().first;
			}
		}
		for (int i = 0; i < (int)al[f].size(); i++) {
			if (tim[al[f][i]] == -1) {
				tim[al[f][i]] = t;
				q.push({al[f][i],t+1});
			}
		}
	}
	while (!stq.empty()) {
		bool repeat = false;
		int sp = stq.front().second;
		if (tim[sp] == -1) {
			tim[sp] = nextspon;
			repeat = true;
			q.push({sp,nextspon+1});
		}
		stq.pop();
		if (!stq.empty()) {
			nextspon = stq.front().first;
		}
		if (repeat) {
			goto loop;
		}
	}
	for (int i = 1; i < n+1; i++) {
		cout << tim[i] << ' ';
	}
} 