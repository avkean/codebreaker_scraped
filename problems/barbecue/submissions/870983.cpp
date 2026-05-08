#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#define int long long 
using namespace std;

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	int n, m, k, d;
	cin >> n >> m >> k >> d;
	
	vector<int> x(k+1);
	for(int i = 1; i <= k; i++){
		cin >> x[i];
	}
	
	vector<vector<int>> dishes(k+1);
	for(int i = 0; i < n; i++){
		int v, t;
		cin >> v >> t;
		dishes[t].push_back(v);
	}
	
	for(int i = 1; i <= k; i++){
		sort(dishes[i].begin(), dishes[i].end(), greater<int>());
	}
	
	vector<int> pits_assigned(k+1, 0);
	vector<int> next_dish(k+1, 0);
	
	priority_queue<pair<int, int>> pq;
	
	for(int type = 1; type <= k; type++){
		if(dishes[type].empty()) continue;
		if(x[type] > d) continue;
		int max_dishes = d / x[type];
		int gain = 0;
		for(int j = 0; j < (int)dishes[type].size() && j < max_dishes; j++){
			gain += dishes[type][j];
		}
		if(gain > 0){
			pq.push({gain, type});
		}
	}
	
	for(int pit = 0; pit < m && !pq.empty(); pit++){
		int gain = pq.top().first;
		int type = pq.top().second;
		pq.pop();
		
		pits_assigned[type]++;
		int dishes_per_pit = d / x[type];
		next_dish[type] += dishes_per_pit;
		
		int new_gain = 0;
		int start = next_dish[type];
		int end = min((int)dishes[type].size(), start + dishes_per_pit);
		for(int j = start; j < end; j++){
			new_gain += dishes[type][j];
		}
		
		if(new_gain > 0){
			pq.push({new_gain, type});
		}
	}
	
	int total = 0;
	for(int type = 1; type <= k; type++){
		int max_can_cook = min((int)dishes[type].size(), pits_assigned[type] * (d / x[type]));
		for(int j = 0; j < max_can_cook; j++){
			total += dishes[type][j];
		}
	}
	
	cout << total;
}
