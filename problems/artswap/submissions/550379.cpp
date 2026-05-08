#include "artswap.h"
#include <bits/stdc++.h>
#include <cmath>
#include <algorithm>
#include <unistd.h>     //required for usleep()

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef tuple<ll,ll,ll> tll;

const int SS = 50004; //CHANGE

#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
template <typename T>
using pbds_set = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

priority_queue<ll> focus;

ll fastCompEngage(vector<ll> &ref){
	pbds_set<ll> prev; ll res = 0;
	for (int i = 0; i < (int)ref.size(); i++){
		prev.insert( -ref[i] );
		res += prev.order_of_key( -ref[i] );
	}
	return res;
}

pll realval(pll A, ll delta) {
	return make_pair(A.first + delta, A.second);
}

struct node{
	ll s, e, m, lazy;
	pll currV;
	node *l, *r;
	node(ll _s, ll _e){
		s = _s, e = _e, m = (s+e)/2, lazy = 0;
		if (s != e){
			l = new node(s, m);
			r = new node(m+1, e);
		}
		
	}
	void build(vector<ll>& arr){
		if (s == e){
			currV = make_pair(arr[s], s);
			return;
		}
		l->build(arr);
		r->build(arr);
		currV = min(l->currV, r->currV);
	}
	void upd(ll x, ll y, ll u){
		if (x == s && y == e){
			lazy += u;
			return;
		}
		if (y <= m) l->upd(x,y,u);
		else if(x > m) r->upd(x,y,u);
		else{
			l->upd(x,m,u);
			r->upd(m+1,y,u);
		}
		currV = min(realval(l -> currV, l -> lazy), realval( r -> currV, r -> lazy) ); 
	}
	pll mn(int x, int y){
		if (x == s && y == e)  return realval(currV, lazy);
		if (y <= m)            return realval(l->mn(x,y), lazy);
		else if(x > m) 		   return realval(r->mn(x,y), lazy);
		else{
			return min( realval(l->mn(x,y), lazy), realval(r->mn(x,y), lazy) ); 
		}	
	}
} *root1, *root2;

void artswap(int N, long long E, int S, int Q){
	vector<ll> res; res.resize(N, INT_MAX);
	
	vector< pll > left, right;
	for (int targ = 3; targ <= N; targ++){
		ll eVal = swap_pieces(2, targ); swap_pieces(2, targ);
		if (E > eVal) left.push_back(  make_pair(abs(eVal - E) / 2, targ) );
		else          right.push_back( make_pair(abs(eVal - E) / 2, targ) );	
	}
	int twoPos = left.size();
	res[ twoPos ] = 2;
	
	
	
	
	vector<ll> rightV; rightV.resize(N + 1, INT_MAX);
	int currInd1 = twoPos; root1 = new node(1, N);
	for (auto [noRem, curr]: right){
		if (noRem == 0) focus.push(curr);
		else            rightV[curr] = noRem;
	}
	root1 -> build(rightV);
	while (!focus.empty()){
		int curr = focus.top(); focus.pop();
		root1 -> upd(curr, N, -1);
		while (true){
			auto [currVal, cardNo] = root1 -> mn(1, N);
			if (currVal > 0) break;
			root1 -> upd(cardNo, cardNo, SS); focus.push(cardNo);
		}
		res[ ++currInd1 ] = curr;
	}
	
	
	
	
	vector<ll> leftV; leftV.resize(N + 1, INT_MAX);
	int currInd2 = twoPos; root2 = new node(1, N);
	for (auto [noRem, curr]: left){
		if (noRem == 0) focus.push(curr);
		else            leftV[curr] = noRem;
	}
	root2 -> build(leftV);
	while (!focus.empty()){
		int curr = focus.top(); focus.pop();
		root2 -> upd(curr, N, -1);
		while (true){
			auto [currVal, cardNo] = root2 -> mn(1, N);
			if (currVal > 0) break;
			root2 -> upd(cardNo, cardNo, SS); focus.push(cardNo);
		}
		res[ --currInd2 ] = curr;
	}
	
	ll ind1Insert = E - fastCompEngage(res);
	res.insert( res.begin() + ind1Insert, 1);
	res.pop_back();
		
	for (int i = 0; i < N; i++) answer(i + 1, res[i]);
}
