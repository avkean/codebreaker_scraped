#include <bits/stdc++.h>
#include "bob.h"
using namespace std;
int n1, b1, cnt1[100005];
vector<pair<int, int>> v1, nv1;

void initBob(int N, std::vector<std::pair<int,int>> V, int B){
	n1 = N, b1 = B, v1 = V;
	for(int i = 0; i < n1; i++) cnt1[v1[i].first]++;
	for(int i = 0; i < n1; i++) if(cnt1[v1[i].first]>1) nv1.push_back(v1[i]);
	v1.clear();
	for(int i = 0; i < nv1.size(); i++) v1.push_back(nv1[i]);
	memset(cnt1, 0, sizeof(cnt1));
	for(int i = 0; i < v1.size(); i++) cnt1[v1[i].second]++;
}
int bob(int M, std::pair<int,int> &guess){
    if(cnt1[b1] == 1) {
		for(int i = 0; i < nv1.size(); i++) {
			if(v1[i].second == b1) guess = v1[i];
		}
	}
	nv1.clear();
	for(int i = 0; i < v1.size(); i++) if(cnt1[v1[i].second]>1) nv1.push_back(v1[i]);
	memset(cnt1, 0, sizeof(cnt1));
	v1.clear();
	for(int i = 0; i < nv1.size(); i++) cnt1[nv1[i].first]++;
	for(int i = 0; i < nv1.size(); i++) if(cnt1[nv1[i].first]>1) v1.push_back(nv1[i]);
	memset(cnt1, 0, sizeof(cnt1));
	for(int i = 0; i < v1.size(); i++) cnt1[v1[i].second]++;
	return 0;
}
