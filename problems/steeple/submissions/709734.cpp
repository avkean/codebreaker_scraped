#include<bits/stdc++.h>

using namespace std;
using ll = int;

const int INF = 1e9;
int n, m;
vector<vector<int>> capacity;
vector<vector<int>> adj;
ll a[251][251] = {0}; 
vector < vector < int > > Ans;
int bfs(int s, int t, vector<int>& parent) {
    fill(parent.begin(), parent.end(), -1);
    parent[s] = -2;
    queue<pair<int, int>> q;
    q.push({s, INF});
 
    while (!q.empty()) {
        int cur = q.front().first;
        int flow = q.front().second;
        q.pop();
        for (int next : adj[cur]) {
            if (parent[next] == -1 && capacity[cur][next]) {
                parent[next] = cur;
                int new_flow = min(flow, capacity[cur][next]);
                if (next == t)
                    return new_flow;
                q.push({next, new_flow});
            }
        }
    }
 
    return 0;
}
 
int maxflow(int s, int t) {
    int flow = 0;
    vector<int> parent(m + 1);
    int new_flow;
 
    while (new_flow = bfs(s, t, parent)) {
        flow += new_flow;
        int cur = t;
        vector <int > vec;
        while (cur != s) {
            int prev = parent[cur];
            vec.push_back(cur);
            capacity[prev][cur] -= new_flow;
            capacity[cur][prev] += new_flow;
            cur = prev;
        }
        Ans.push_back(vec);
    }
 
    return flow;
} 

int main() {
	ios::sync_with_stdio();
	cin.tie(0);
	cout.tie(0);
	ll r, x,x1, y1, x2, y, y2, x_bosoo, y_hevtee, x_hevtee_low, x_hevtee_high, y_bosoo_low, y_bosoo_high, i, j, ans, t;

	cin >> n;
	m = n + 1;
	capacity.resize(m + 1, vector < int > (m + 1, 0));
	adj.resize(m + 1);
	vector < pair < pair < int, int > , int > > bosoo, hevtee;
	for (i= 1; i <= n; i ++) {
		cin >> x1 >> y1 >>x2 >> y2;
		if ( x1 == x2) {
			if ( y1 > y2) {
				swap(y1, y2);
			}
			bosoo.push_back(make_pair(make_pair(x1, y1), y2));
			continue;
		}
		if ( y1 == y2) {
			if (x1 > x2) {
				swap(x1, x2);
			}
			hevtee.push_back(make_pair(make_pair(y1, x1), x2));
			continue;
		}
	}
	for (i = 0; i < bosoo.size(); i++) {
		for (j = 0; j < hevtee.size(); j ++) {
			x_bosoo = bosoo[i].first.first;
			y_hevtee = hevtee[j].first.first; 
			y_bosoo_low = bosoo[i].first.second;
			y_bosoo_high = bosoo[i].second;
			x_hevtee_low = hevtee[j].first.second;
			x_hevtee_high = hevtee[j].second;
			if ( x_bosoo >= x_hevtee_low && x_bosoo <= x_hevtee_high && y_hevtee >= y_bosoo_low && y_hevtee <= y_bosoo_high) {
				x = i + 1;
				y = j + bosoo.size() + 1;
				adj[x].push_back(y);
				adj[y].push_back(x);
				capacity[x][y] = 1e9;
			}
		}
	}
	
	for (i = 0; i < bosoo.size(); i ++) {
		adj[0].push_back(i + 1);
		adj[i + 1].push_back(0);
		capacity[0][i + 1] = 1;
	}
	for (i = 0; i < hevtee.size(); i ++) {
		adj[m].push_back(i + 1 + bosoo.size());
		adj[i + 1 + bosoo.size()].push_back(m);
		capacity[i + 1 + bosoo.size()][m] = 1;
	}
	cout <<n - maxflow(0, m) << endl;
	
	
}
