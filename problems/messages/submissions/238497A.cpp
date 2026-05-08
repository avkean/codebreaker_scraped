#include <bits/stdc++.h>
#include "alice.h"
using namespace std;
int n, r, cnt[100005], cnt2[100005], ans = 0;
vector<pair<int, int>> v, nv;

void initAlice(int N, std::vector<std::pair<int,int>> V, int R){
	n = N, r = R, v = V;
	for(int i = 0; i < n; i++) cnt[v[i].first]++;
}
int alice(int M, std::pair<int,int> &guess){
	if(cnt[r] == 1) {
		for(int i = 0; i < v.size(); i++) {
			if(v[i].first == r) guess = v[i];
		}
	}
	nv.clear();
	for(int i = 0; i < v.size(); i++) if(cnt[v[i].first]>1) nv.push_back(v[i]);
	memset(cnt, 0, sizeof(cnt));
	v.clear();
	for(int i = 0; i < nv.size(); i++) cnt[nv[i].second]++;
	for(int i = 0; i < nv.size(); i++) if(cnt[nv[i].second]>1) v.push_back(nv[i]);
	memset(cnt, 0, sizeof(cnt));
	for(int i = 0; i < v.size(); i++) cnt[v[i].first]++;
	return 0;
}
