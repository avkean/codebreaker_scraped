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

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, k, m, a, t, b;
	cin>>n>>k>>m;
	multiset<pair<int, pii> > s;
	priority_queue<pair<int, pii>, vector<pair<int, pii> >, greater<pair<int, pii> > > pq;
	for (int i=1; i<=k; ++i)cin>>a, s.insert(mp(a, mp(0ll, i)));
	while (m--){
		cin>>t>>a>>b;
		while (pq.size()&&pq.top().fi<=t)s.insert(mp(pq.top().se.fi, mp(pq.top().fi, pq.top().se.se))), pq.pop();
		int temp=t;
		if (s.empty()){
			temp=pq.top().fi;
			while (pq.size()&&pq.top().fi==temp)s.insert(mp(pq.top().se.fi, mp(pq.top().fi, pq.top().se.se))), pq.pop();
		}
		pair<int, pii> res=mp(LLONG_MAX/2, mp(0ll, 0ll));
		auto it=s.lower_bound(mp(a, mp(0ll, 0ll)));
		if (it!=s.end())res=*it;
		if (it!=s.begin()){
			--it;
			it=s.lower_bound(mp(it->fi, mp(0ll, 0ll)));
			if (abs(it->fi-a)<abs(res.fi-a))res=*it;
			else if (abs(it->fi-a)==abs(res.fi-a)&&it->se.fi<res.se.fi)res=*it;
			else if (abs(it->fi-a)==abs(res.fi-a)&&it->se.fi==res.se.fi&&it->se<res.se)res=*it;
		}
		s.erase(s.lower_bound(res));
		pq.push(mp(temp+abs(b-a)+abs(res.fi-a), mp(b, res.se.se)));
		cout<<res.se.se<<" "<<temp-t+abs(res.fi-a)<<"\n";
	}
}