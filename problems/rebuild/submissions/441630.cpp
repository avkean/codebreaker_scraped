#include "rebuild.h"
#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

vector<int> dsu;

int fp(int a){
	if (dsu[a]==-1)return a;
	return dsu[a]=fp(dsu[a]);
}

void merge(int a, int b){
	a=fp(a), b=fp(b);
	if (a==b)return;
	dsu[a]=b;
}

bool rebuild(int n, vector<int> d, bool k){
	set<pii> s;
	dsu.assign(n, -1);
	vector<pii> ans;
	for (int i=0; i<n; ++i)s.insert(mp(d[i], i));
	while (!s.empty()){
		int c=s.begin()->se, t=s.begin()->fi;
		vector<pii> temp;
		s.erase(s.begin());
		if (s.size()<t)return 0;
		while (t--){
			int node=(--s.end())->se, count=(--s.end())->fi;
			s.erase(--s.end());
			if (count>1)temp.pb(mp(count-1, node));
			merge(c, node);
			ans.pb(mp(c, node));
		}
		for (auto a:temp)s.insert(mp(a.fi, a.se));
	}
	if (k)for (int i=0; i<n; ++i)if (fp(i)!=fp(0))return 0;
	for (auto a:ans)build_road(a.fi, a.se);
	return 1;
}

