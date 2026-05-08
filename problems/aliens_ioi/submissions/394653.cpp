#include <bits/stdc++.h>
//#include "bits_stdc++.h"
#define f first
#define s second
#define mp make_pair
#define pb push_back
#define lb lower_bound
#define ub upper_bound
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<ll, string> ps;
typedef pair<ll, ll> pi;
#pragma once
ll N;
ll ans;
ll const INF = 1e12+5;
vector<pi> range, urange;
bool compare(pi a, pi b)
{
	if (a.f!=b.f) return a.f < b.f;
	else return a.s>b.s;
}
struct line{
	ll m, c, id;
	line (ll m, ll c, ll id): m(m), c(c), id(id){}
	ll operator()(ll x){return m*x+c;}
};

deque <line> cht;

pi query(ll x){
	while (cht.size()>1){
		if (cht[0](x)>cht[1](x))cht.pop_front();
		else break;
	}
	return mp(cht[0](x), cht[0].id);
}

long double intersect(line a, line b){
	return (long double)(b.c-a.c)/(a.m-b.m);
}

void insert(ll m, ll c, ll id){
	line l = line(m, c, id);
	while (!cht.empty()&&cht.back().m==m){
		if (cht.back().c>c)cht.pop_back();
		else return;
	}
	while (cht.size()>1){
		int s = cht.size();
		if (intersect(cht[s-1], l)<=intersect(cht[s-2], l))cht.pop_back();
		else break;
	}
	cht.push_back(l);
}

ll solve(ll mid)
{
	vector<ll> dp(N, INF);
	vector<ll> counter(N, 0);
	dp[0] = 0;
	cht.clear();
	for (ll j=1; j<N; ++j)
	{
		insert(-2*urange[j].f, urange[j].f*urange[j].f + dp[j-1] - max(0LL, urange[j-1].s - urange[j].f + 1)*max(0LL, urange[j-1].s - urange[j].f + 1), counter[j-1]);
		pi ret =  query(urange[j].s+1);
		dp[j] = ret.f + (urange[j].s+1)*(urange[j].s+1) + mid;
		counter[j] = ret.s+1;
	}
	
	ans = dp[N-1];
	return counter[N-1];
}
long long take_photos(int n, int m, int k, std::vector<int> r, std::vector<int> c)
{
	ll K=k;
	ll M= m;
	range.resize(n);
	urange.pb(mp(-INF, -INF));
	for (ll i=0; i<n; ++i) range[i]=mp(min(r[i], c[i]), max(r[i], c[i]));
	sort(range.begin(), range.end(), compare);
	for (ll i=0; i<n; ++i)
	{
		if (i== 0 || (!(range[i].f>=urange.back().f &&  range[i].s<=urange.back().s))) {urange.pb(range[i]);}
	}
	N=urange.size();
	ll lo = 0, hi = M*M+1;
	while (lo!=hi)
	{
		 ll mid = (lo+hi)/2;
		 if (solve(mid)>k) lo = mid+1;
		 else hi = mid;
	}
	solve(hi);
	return ans - hi*K;

}