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

int sum=0, k;
multiset<int> top, down;

void bal(){
	if (down.size()){
		auto it=down.end();--it;
		top.insert(*it);
		sum+=*it;
		down.erase(it);
	}
	while (top.size()>k){
		down.insert(*top.begin());
		sum-=*top.begin();
		top.erase(top.begin());
	}
}

void del(int num){
	if (down.size()){
		auto it=down.end();--it;
		if (*it<num)top.erase(top.lower_bound(num)), sum-=num;
		else down.erase(down.lower_bound(num));
	}
	else top.erase(top.lower_bound(num)), sum-=num;
}

int32_t main(){
	int n, l, ans=0;
	cin>>n>>k>>l;
	vector<pii> vect(n);
	for (int i=0; i<n; ++i)cin>>vect[i].fi>>vect[i].se;
	sort(vect.begin(), vect.end());
	int p=0;
	for (int r=0; r<n; ++r){
		while (vect[r].fi-vect[p].fi>l)del(vect[p].se), bal(), ++p;
		down.insert(vect[r].se), bal();
		ans=max(ans, sum);
	}
	cout<<ans;
}
