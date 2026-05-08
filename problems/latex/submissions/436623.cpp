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

int eval(pii line, int x){
	return line.first*x+line.second;
}

long double intersect(pii a, pii b){
	return (long double)(b.second-a.second)/(a.first-b.first);
}

struct node{
	int s, e, m;
	node *l, *r;
	deque<pair<pii, int> > cht;
	
	pii calc(int x){
		while (cht.size()>1){
			if (eval(cht[0].fi, x)>eval(cht[1].fi, x))cht.pop_front();//for min change the less than to more than
			else break;
		}
		return mp(eval(cht[0].fi, x), cht[0].se);
	}
	
	void insert(int m, int c, int id){
		pii line = mp(m, c);
		while (!cht.empty()&&cht.back().fi.first==m){
			if (cht.back().fi.second>c)cht.pop_back();//for min change the less than to more than
			else return;
		}
		while (cht.size()>1){
			int s = cht.size();
			if (intersect(cht[s-1].fi, line)<=intersect(cht[s-2].fi, line))cht.pop_back();
			else break;
		}
		cht.push_back(mp(line, id));
	}
	
	node(int S, int E){
		s = S, e = E, m = (s+e)/2;
		if (s!=e){
			l = new node(s, m);
			r = new node(m+1, e);
		}
	}
	void up(int ind, int a, int b){
		insert(a, b, ind);
		if (s==e)return;
		else{
			if (ind<=m)l->up(ind, a, b);
			else r->up(ind, a, b);
		}
	}
	pii query(int left, int right, int num){
		if (s==left && e==right)return calc(num);
		if (right<=m)return l->query(left, right, num);
		else if (left>m)return r->query(left, right, num);
		else return min(l->query(left, m, num), r->query(m+1, right, num));
	}
}*st;

int32_t main(){
	int n=0, k, l=0;
	string s;
	cin>>k;
	vector<string> vect(1, "");
	vector<int> psum(1, 0);
	while (cin>>s)++n, vect.pb(s), psum.pb(psum.back()+s.size()+1);
	vector<int> dp(n+1, 0), par(n+1, 0);
	st = new node(0, n);
	st->up(0, 0, 0);
	for (int i=1; i<=n; ++i){
		while (psum[i]-psum[l]-1>k)++l;
		pii res = st->query(l, i-1, psum[i]);
		dp[i]=res.fi+k*k-2*k*(psum[i]-1)+psum[i]*psum[i]-2*psum[i]+1;
		par[i]=res.se;
		st->up(i, -2*psum[i], 2*k*psum[i]+2*psum[i]+psum[i]*psum[i]+dp[i]);
	}
	deque<vector<string> > ans;
	int c=n;
	while (c){
		vector<string> temp;
		for (int i=par[c]+1; i<=c; ++i)temp.pb(vect[i]);
		ans.push_front(temp);
		c=par[c];
	}
	for (auto a:ans){
		for (int i=0; i<a.size(); ++i){
			cout<<a[i];
			if (i!=a.size()-1)cout<<" ";
		}
		cout<<"\n";
	}
}
