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

bool custom(pii a, pii b){
	if (a.se==b.se)return a.fi>b.fi;
	return a.se<b.se;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, ans=0;
	cin>>n;
	vector<pii> vect(n);
	for (int i=0; i<n; ++i)cin>>vect[i].fi>>vect[i].se;
	sort(vect.begin(), vect.end(), custom);
	multiset<int> s;
	for (auto c:vect){
		if (s.size()&&s.upper_bound(c.fi)!=s.end())s.erase(s.upper_bound(c.fi)), ++ans;
		s.insert(c.fi-c.se);
	}
	cout<<ans;
}