#include "graphcraft.h"
#include <cstdio>
#include <vector>
#include <iostream>
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define f first
#define s second
#define ii pair<ll, ll>
#define iii tuple<ll, ll, ll>
#define vll vector<ll>
#define eb emplace_back

#define rep(i,a,b) for (ll i = (a); i<(b); i++)
#define reps(i,a,b) for (ll i = (a); i<=(b); i++)
#define backrep(i,a,b) for (ll i = (a); i>(b); i--)
#define backreps(i,a,b) for (ll i = (a); i>=(b); i--)
#define all(x) (x).begin(), (x).end()

const bool dbg = false;
const bool tc = 0;

template<typename... Args>
void debug_print(const char* names, const Args&... args) {
    cout << "[" << names << "] = ";
    ((cout << args << " "), ...);  // fold works here
    cout << '\n';
}
#define debug(...) if(dbg) debug_print(#__VA_ARGS__, __VA_ARGS__)

const ll MOD = 1e9+7;
const ll maxn = 5e5+23;

ll dp[maxn], state[maxn];
vector<ii> adjlist[maxn];

ll dfs(ll s, ll e, ll w) {
	
	if (state[s]==2) {
		if (dp[s] == -1) return -1;
		else return dp[s]*w;
	}
	
	state[s] = 1;
	
	dp[s] = (s==0);
	
	for (auto [u, amt] : adjlist[s]) {
		
		debug(s, u, amt);
		
		if (state[u] == 1) return -1;
		
		ll curr = dfs(u, s, amt);
		if (curr == -1) return -1;
		dp[s] += curr;
		dp[s] %= MOD;
	}
	
	state[s] = 2;
	
	debug(s, dp[s]);
	return dp[s]*w;
}

int graphcraft(int N, int C, vector< pair<int, int> > V[]) {
	
	ll n = N, c = C;
	memset(dp, -1, sizeof(dp));
	
	reps(i, 1, n) {
		for (auto u : V[i]) {
			adjlist[i].eb(u.f, u.s); // type, quantity // reversed edge
			debug(i,u.f,u.s);
		}
	}
	
    return dfs(c, -1, 1);
}