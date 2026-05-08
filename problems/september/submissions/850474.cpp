#include<bits/stdc++.h>
#include "september.h"
using namespace std;
#define inf LLONG_MAX/20
#define fastio() ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pb push_back
#define pf push_front
#define popb pop_back
#define popf pop_front
#define fr front
#define bk back
#define fi first
#define se second

// typedefs
typedef long long ll;
typedef long double ld;
typedef pair<ll,ll> pi;
typedef pair<string, ll> psi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

// nodes are already topologically sorted

/*
 * very nice graph but not-graph problem
 * goal: find max number of days K (partition the observation list)
 * when is it legal to end a day?
	* 1) every volunteer records the exact same set of leaves falling --> S[0], S[1], ... are just permutations of 0 -> N-1
	* --> valid when all M volunteers record the exact same set of leaves (order not necessary) up to that point. how to do?
		* 1) use S[0] as baseline timeline
		* 2) map where each node appears in S[0], in other words, pos[node] = S[0][i] <=> pos[S[0][i]]=i;
		* 3) if want to end day at pos i, iterate through all the volunteers to see if they end at least on pos i (or before).
		* 	 if not, extend.
	* 2) parent --> implies order
	* if a parent and its corresponding child fall on different days, THE CHILD MUST FALL FIRST
	* if a parent falls before its corresponding child --> must fall on THE SAME DAY (remember, order does not matter)
	* solution: stretch back the parent until it stores the child
*/

int solve(int N, int M, std::vector<int> F, std::vector<std::vector<int>> S) {
	// N: nodes
	// M: # of vectors in S (how many lists there are)
	// F: adj list, for each element i its parent is F[i]
	// S: list of lists (idk man)
	vector<int> pos(N);
	// root node 0 never falls
	for(int i=0;i<N-1;i++){
		pos[S[0][i]]=i;
	}
	vector<int> pref=pos;
	for(int i=N-1;i>=1;i--){
		int par=F[i];
		// go back until find child
		if(par!=-1){ // if not root node
			pref[par]=max(pref[par],pref[i]);
		}
	}
	int ans=0;
	int mx=0;
	for(int i=0;i<N-1;i++){
		for(int j=0;j<M;j++){
			int node=S[j][i];
			mx=max(mx,pref[node]);
		}
		if(mx==i) ans++;
	}
	return ans;
}
