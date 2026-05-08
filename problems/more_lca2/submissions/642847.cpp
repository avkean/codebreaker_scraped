#include "more_lca2.h"
#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3")
vector<int> p, j, h, pre;
int lca(int x, int y) {
	if(h[x] > h[y])
		swap(x, y);
	while(h[y] > h[x])
		y = (h[j[y]] < h[x] ? p[y] : j[y]);
	while(x != y) {
		if(j[x] == j[y])
			x = p[x], y = p[y];
		else
			x = j[x], y = j[y];
	}
	return x;
}
void init(int n, vector<int> p) {
	::p = p;
	j = vector<int>(n,0);
	h = vector<int>(n,0);
	pre = vector<int>(n,1);
	for(int i=n;--i;)
		pre[p[i]] += pre[i];
	for(int i=1;i<n;i++) {
		pre[i] = exchange(pre[p[i]], pre[p[i]] - pre[i]);
		h[i] = h[p[i]] + 1;
		j[i] = (h[j[j[p[i]]]] + h[p[i]] == 2 * h[j[p[i]]] ? j[j[p[i]]] : p[i]);
	}
}
int findLCA(int k, vector<int> v) {
	pair<int,int> mn = {200'069,0}, mx = {-1,0};
	for(auto i: v) {
		mn = min(mn, {pre[i], i});
		mx = max(mx, {pre[i], i});
	}
	return lca(mn.second,mx.second);
}