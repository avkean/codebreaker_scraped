#include "elephants.h"
#include <bits/stdc++.h>
using namespace std;
const int MAXB = 1000;
const int MAXN = 150005;
const int inf = 1e9 + 7;

int nums, width, bsz, ngrp;
vector<int> grps[MAXB], minamt[MAXB], reach[MAXB];
map<int, int> mp;
int pos[MAXN], rt[MAXB];

void recalc(int gind){
	int gsz = grps[gind].size();
	minamt[gind] = vector<int>(gsz);
	reach[gind] = vector<int>(gsz);
	for (int i = gsz - 1, far = gsz - 1; i >= 0; i--){
		int posi = grps[gind][i];
		while (posi + width < grps[gind][far]) far--;
		if (far == gsz - 1) {
			minamt[gind][i] = 1;
			reach[gind][i] = posi + width;
		}
		else{
			minamt[gind][i] = minamt[gind][far + 1] + 1;
			reach[gind][i] = reach[gind][far + 1];
		}
	}
}

void rebuild(){
	for (int gind = 0; gind < ngrp; gind++) grps[gind].clear();
	auto it = mp.begin();
	ngrp = 0;
	for (int i = 0; it != mp.end(); i++, it++){
		if (i % bsz == 0) {
			if (ngrp != 0) rt[ngrp - 1] = it->first - 1;
			ngrp++;
		}
		grps[ngrp - 1].push_back(it->first);
	}
	rt[ngrp - 1] = inf;
	for (int gind = 0; gind < ngrp; gind++) recalc(gind);
}

void init(int N, int L, int X[]){
	nums = N;
	width = L;
	bsz = 698;
	for (int i = 0; i < nums; i++){
		pos[i] = X[i];
		mp[pos[i]]++;
	}
}

int uind = -1;
int update(int i, int y){
	uind++;
	if (uind % bsz == 0) rebuild();
	mp[pos[i]]--;
	if (mp[pos[i]] == 0){
		for (int gind = 0; gind < ngrp; gind++)
			if (pos[i] <= rt[gind]){
				auto it = lower_bound(grps[gind].begin(), grps[gind].end(), pos[i]);
				grps[gind].erase(it);
				recalc(gind);
				break;
			}
		mp.erase(pos[i]);
	}
	pos[i] = y;
	mp[pos[i]]++;
	if (mp[pos[i]] == 1){
		for (int gind = 0; gind < ngrp; gind++)
			if (pos[i] <= rt[gind]){
				auto it = lower_bound(grps[gind].begin(), grps[gind].end(), pos[i]);
				grps[gind].insert(it, pos[i]);
				recalc(gind);
				break;
			}
	}
	int ans = 0, cpos = -1;
	for (int i = 0; i < ngrp; i++){
		if (grps[i].empty() || cpos >= grps[i].back()) continue;
		int ind = upper_bound(grps[i].begin(), grps[i].end(), cpos) - grps[i].begin();
		ans += minamt[i][ind];
		cpos = reach[i][ind];
	}
	return ans;
}