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
using namespace std;

#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, a, ans=0;
	cin>>n>>a;
	stack<pii> st;
	st.push(mp(a, 0));
	for (int i=1; i<n; ++i){
		cin>>a;
		if (a>st.top().fi)st.push(mp(a, 1));
		else{
			int mx=0;
			while (st.size()&&st.top().fi>=a)mx=max(mx, st.top().se), st.pop();
			if (st.size())st.push(mp(a, mx+1));
			else st.push(mp(a, 0)), ans=max(ans, mx);
		}
	}
	while (st.size())ans=max(ans, st.top().se), st.pop();
	cout<<ans;
}
