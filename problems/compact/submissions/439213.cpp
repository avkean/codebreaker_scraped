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

struct node{
	int s, e, m, val;
	node *l, *r;
	
	node(int S, int E){
		s = S, e = E, m = (s+e)/2;
		val=0;
		if (s!=e){
			l = new node(s, m);
			r = new node(m+1, e);
		}
	}
	void up(int ind, int nv){
		if (s==e)val=nv;
		else{
			if (ind<=m)l->up(ind, nv);
			else r->up(ind, nv);
			val = min(l->val, r->val);
		}
	}
	int query(int left, int right){
		if (left>right)return LLONG_MAX/2;
		if (s==left && e==right)return val;
		if (right<=m)return l->query(left, right);
		else if (left>m)return r->query(left, right);
		else return min(l->query(left, m), r->query(m+1, right));
	}
}*st;

int32_t main(){
	int n, k, d, l=0;
	cin>>n>>k>>d;
	vector<int> dp(n+1, LLONG_MAX/2), vect(n+1);
	multiset<int> s;
	st = new node(0, n);
	for (int r=1; r<=n; ++r){
		cin>>vect[r];
		s.insert(vect[r]);
		while (*(--s.end())-*s.begin()>d)++l, s.erase(s.lower_bound(vect[l]));
		dp[r]=st->query(l, r-k)+1;
		st->up(r, dp[r]);
	}
	cout<<(dp[n]>=LLONG_MAX/2?-1:dp[n]);
}
