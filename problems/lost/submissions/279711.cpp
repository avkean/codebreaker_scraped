#include "lost.h"
#include <bits/stdc++.h>
using namespace std;
int nums, mp[1 << 16];
vector<pair<int, bool>> adj[1 << 15];

void plant_mushrooms(int N) {
	nums = N;
	for (int i = 0; i < (1 << 15); i++)
		for (int j = 0; j <= 1; j++)
			adj[i].push_back({((i << 1) | j) & ((1 << 15) - 1), j});
	vector<bool> seq(16, 0); // extra 0 in front due to 1-index
	int curr = 0;
	while (!adj[curr].empty()){
		auto nxt = adj[curr].back(); adj[curr].pop_back();
		int nn = nxt.first; bool ne = nxt.second;
		seq.push_back(ne);
		curr = nn;
	}
	for (int i = 1; i <= N; i++)
		if (seq[i])
			plant_mushroom_on(i);
	int x = 0;
	for (int i = 1; i <= 16; i++) x = (x << 1) | seq[i];
	mp[x] = 1;
	for (int i = 17; i <= N; i++){
		x = ((x << 1) | seq[i]) & ((1 << 16) - 1);
		mp[x] = i - 15;
	}
}

void play_game() {
	int x = check_mushroom();
	for (int i = 0; i < 15; i++){
		if (!walk_right()){
			answer(nums - i);
			return;
		}
		x = (x << 1) | check_mushroom();
	}
	answer(mp[x]);
}