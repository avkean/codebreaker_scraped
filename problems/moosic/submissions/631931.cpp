#include <cstdio>
#include <stdio.h>
#include <stdbool.h>
#include <iostream>
#include <map>
#include <vector>
#include <climits>
#include <stack>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
#include <numeric>
#include <cassert>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int w, n, k, total=0, val=0, ans=0;
vector<pii> vect;
multiset<pii> top, down;

void bal(){
	while (top.size()<w&&down.size()){
		total-=(--down.end())->fi/2;
		top.insert(*(--down.end()));
		down.erase((--down.end()));
	}
	while (top.size()&&down.size()&&top.begin()->fi<(--down.end())->fi){
		pii a=*top.begin(), b=*(--down.end());
		top.erase(a);
		down.erase(b);
		top.insert(b);
		down.insert(a);
		total-=b.fi/2-a.fi/2;
	}
}

void add(int i){
	down.insert(mp(vect[i].fi, i));
	total+=vect[i].fi;
	val+=vect[i].se;
	bal();
}

void del(int i){
	val-=vect[i].se;
	auto it=top.find(mp(vect[i].fi, i));
	if (it!=top.end())top.erase(mp(vect[i].fi, i)), total-=(vect[i].fi+1)/2;
	else down.erase(mp(vect[i].fi, i)), total-=vect[i].fi;
	bal();
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>w>>k;
	vect.resize(n);
	for (int i=0; i<n; ++i)cin>>vect[i].se;
	for (int i=0; i<n; ++i)cin>>vect[i].fi;
	for (int l=0, r=0; r<n; ++r){
		add(r);
		while (total>k)del(l), ++l;
		ans=max(ans, val);
	}
	cout<<ans;
}
