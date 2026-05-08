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
	int n, q, a, b, c=1;
	cin>>n;
	vector<int> l(n+1), r(n+1), dist(n+1, 0), temp;
	for (int i=1; i<=n; ++i)cin>>l[i]>>r[i];
	for (int i=1; i; i=l[i])if (r[i])temp.pb(r[i]);
	queue<vector<int> > pq;
	pq.push(temp);
	while (pq.size()){
		vector<int> vect=pq.front();
		pq.pop();
		vector<int> left, right;
		for (auto num:vect){
			dist[num]=c;
			if (l[num])left.pb(l[num]);
			if (r[num])right.pb(r[num]);
		}
		++c;
		if (left.size())pq.push(left);
		if (right.size())pq.push(right);
	}
	cin>>q;
	while (q--){
		cin>>a>>b;
		if (dist[a]>=dist[b])cout<<"TAK\n";
		else cout<<"NIE\n";
	}
}