#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#include "swapper.h"
void swapper(int N, int boxes[]){
	vector<vector<int>> c;
	bool a[2005];
	for (int i = 0;  i <= 2*N; i++){
		a[i] = false;
	}
	int it = 0;
	while(it < 2*N){
		c.push_back({});
		while (a[it]){
			it++;
		}
		if (it == 2*N){
			break;
		}
		int k = it;
		while(!a[k]){
			c.back().push_back(boxes[k]);
			a[k] = true;
			k = boxes[k];
		}
	}
	for (int i = 0; i < c.size(); i++){
		if (c[i].size() > N){
			swapKeys(c[i][c[i].size()/2],c[i][0]);
			break;
		}
	}
}