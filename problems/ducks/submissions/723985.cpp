#include "ducks.h"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct seg {
	int n, h;
	vector<pair<int,int>> val;
	vector<int> lazy;
	seg(int _n): n(_n), h(32-__builtin_clz(n)), lazy(n,0), val(2*n) {
		for(int i=0;i<n;i++)
			val[i+n] = {0,i};
		for(int i=n;--i;)
			val[i]=min(val[i<<1],val[i<<1|1]);
	}
	void calc(int x) {
		val[x] = min(val[x<<1],val[x<<1|1]);
		val[x].first += lazy[x];
	}
	void app(int x, int v) {
		val[x].first += v;
		if(x < n)
			lazy[x] += v;
	}
	void push(int x) {
		for(int i=h;i;i--) {
			int y = x >> i;
			app(y<<1,lazy[y]);
			app(y<<1|1,lazy[y]);
			lazy[y] = 0;
		}
	}
	void build(int x) {
		while(x>>=1) calc(x);
	}
	void up(int l, int r, int v) {
		int l0=l+n, r0=r+n;
		push(l0);
		push(r0);
		for(l+=n,r+=n+1;l<r;l>>=1,r>>=1) {
			if(l&1)
				app(l++,v);
			if(r&1)
				app(--r,v);
		}
		build(l0);
		build(r0);
	}
	pair<int,int> qry(int l, int r) {
		push(l+=n);
		push(r+=n);
		pair<int,int> ans = {1e9,0};
		for(r++;l<r;l>>=1,r>>=1) {
			if(l&1)
				ans=min(ans,val[l++]);
			if(r&1)
				ans=min(ans,val[--r]);
		}
		return ans;
	}
};
bool possible(int N, int M, std::vector<pair<int,long long>> duck, std::vector<pair<long long,int>> seed, long long time) {
	reverse(duck.begin(),duck.end());
	set<int> pos;
	for(int i=0;i<M;i++)
		pos.insert(i);
	pos.insert(M);
	seed.push_back({1LL<<47,0});
	seg cnt(M);
	auto upVal = [&cnt,&pos,&seed](set<int>::iterator it) {
		seed[*it].second = seed[*it].second % (seed[*next(it)].first - seed[*it].first) + cnt.qry(*it,*it).first * (seed[*next(it)].first - seed[*it].first);
	};
	auto upCnt = [&cnt,&pos,&seed](set<int>::iterator it) {
		int curCnt = cnt.qry(*it,*it).first;
		cnt.up(*it,*it,seed[*it].second / (seed[*next(it)].first - seed[*it].first) - curCnt);
	};
	for(auto it=pos.begin();next(it)!=pos.end();it++)
		upCnt(it);
	for(auto [X, P]: duck) if(P < time) {
		auto proc = [&X,&cnt,&upVal,&upCnt,&pos,&seed](set<int>::iterator it, long long val) {
			while(1) {
				upVal(it);
				int use = min(val, (long long)seed[*it].second);
				val -= use;
				seed[*it].second -= use;
				if(seed[*it].second == 0) {
					if(it != pos.begin())
						upVal(prev(it));
					cnt.up(*it,*it,1LL<<30);
					it = pos.erase(it);
					if(it != pos.begin())
						upCnt(prev(it));
				} else
					upCnt(it);
				if(val) {
					if(it == pos.begin() || seed[*prev(it)].first < X)
						return 0;
					it--;
				} else
					break;
			}
			return 1;
		};
		int idx = lower_bound(seed.begin(),seed.end(),make_pair((long long)X+P+1,0)) - seed.begin();
		auto it0 = pos.lower_bound(idx);
		if(it0==pos.begin()||seed[*prev(it0)].first < X)
			return 0;
		if(seed[*it0].first >= X + time) {
			if(!proc(prev(it0), time - P))
				return 0;
			continue;
		}
		if(!proc(prev(it0), seed[*it0].first - X - P))
			return 0;
		while(1) {
			auto [mnV, mnP] = cnt.qry(*it0,M-1);
			if(mnV)
				mnP = 1e9;
			idx = lower_bound(seed.begin(),seed.end(),make_pair(X+time+1,0)) - seed.begin();
			mnP = min(mnP, *--pos.lower_bound(idx));
			cnt.up(*it0,mnP-1,-1);
			it0 = pos.lower_bound(mnP);
			long long need = min(time + X - seed[*it0].first, seed[*next(it0)].first - seed[*it0].first);
			if(!proc(it0++, need))
				return 0;
			if(seed[*it0].first >= time + X)
				break;
		}
	}
	return 1;
}
long long max_movement(int N, int M, std::vector<int> X, std::vector<int> P, std::vector<int> Y, std::vector<int> T) {
	vector<pair<int,long long>> duck;
	vector<pair<long long,int>> seed;
	for(int i=0;i<N;i++)
		duck.push_back({X[i],P[i]});
	for(int i=0;i<M;i++)
		seed.push_back({Y[i],T[i]});
	sort(duck.begin(),duck.end());
	sort(seed.begin(),seed.end());
	long long ans = 0;
	for(int i=47;i--;)
		if(possible(N,M,duck,seed,ans|(1LL<<i)))
			ans|=(1LL<<i);
	return ans;
} 