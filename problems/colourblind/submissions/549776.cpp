#include <iostream>
#include <bits/stdc++.h>
#include <map>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unistd.h>     //required for usleep()

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef tuple<ll,ll,ll> tll;
typedef tuple<ll, pll, pll> fE;

vector<vector<ll> > R, G, B;
vector< pll > theLight;
const ll maxN = 702, MX = 1e18;

ll omurisu(ll r1, ll c1, ll r2, ll c2){
	return max({
		abs( R[r1][c1] - R[r2][c2] ),
		abs( G[r1][c1] - G[r2][c2] ),
		abs( B[r1][c1] - B[r2][c2] ),
	});
}
class unionSet {
	public:
	pll parent[maxN][maxN];
	pll rgbCri[3][maxN][maxN];
	void init(int H, int W){
		for (int i = 0; i < H; i++){
			for (int j = 0; j < W; j++){
				parent[i][j] = make_pair(i, j);
				rgbCri[0][i][j].first = R[i][j], rgbCri[0][i][j].second = R[i][j];
				rgbCri[1][i][j].first = G[i][j], rgbCri[1][i][j].second = G[i][j];
				rgbCri[2][i][j].first = B[i][j], rgbCri[2][i][j].second = B[i][j];
			}
		} 	
	}
	pll findParent(ll i, ll j){
		if (make_pair(i, j) == parent[i][j]) return parent[i][j];
		return parent[i][j] = findParent( parent[i][j].first, parent[i][j].second );
	}
	bool join(ll r1, ll c1, ll r2, ll c2){
		auto [rP1, cP1] = findParent(r1, c1);
		auto [rP2, cP2] = findParent(r2, c2);
		if (rP1 == rP2 && cP1 == cP2) return true;
		
		parent[rP2][cP2] = make_pair(rP1, cP1);
		rgbCri[0][rP1][cP1].first  = min(rgbCri[0][rP1][cP1].first,  rgbCri[0][rP2][cP2].first);
		rgbCri[0][rP1][cP1].second = max(rgbCri[0][rP1][cP1].second, rgbCri[0][rP2][cP2].second);
		
		rgbCri[1][rP1][cP1].first  = min(rgbCri[1][rP1][cP1].first,  rgbCri[1][rP2][cP2].first);
		rgbCri[1][rP1][cP1].second = max(rgbCri[1][rP1][cP1].second, rgbCri[1][rP2][cP2].second);
		
		rgbCri[2][rP1][cP1].first  = min(rgbCri[2][rP1][cP1].first,  rgbCri[2][rP2][cP2].first);
		rgbCri[2][rP1][cP1].second = max(rgbCri[2][rP1][cP1].second, rgbCri[2][rP2][cP2].second);	
		
		return false;
	}
	ll getMaxDist(int r1, int c1){
		auto [rP1, cP1] = findParent(r1, c1);
		return max({
			rgbCri[0][rP1][cP1].second - rgbCri[0][rP1][cP1].first,
			rgbCri[1][rP1][cP1].second - rgbCri[1][rP1][cP1].first,
			rgbCri[2][rP1][cP1].second - rgbCri[2][rP1][cP1].first
		});
	}
};
void init(int H, int W, int Q, int S, vector<vector<ll> > _r, vector<vector<ll> > _g, vector<vector<ll> > _b){
	R = _r, G = _g, B = _b;
	unionSet us; us.init(H, W);
	priority_queue< fE, vector<fE>, greater<fE> > minPq;
	for (int currRow = 0; currRow < H; currRow++){
		for (int currCol = 0; currCol < W; currCol++){
			if (currRow != H - 1)
				minPq.push( make_tuple( omurisu(currRow, currCol, currRow + 1, currCol), make_pair(currRow, currCol), make_pair(currRow + 1, currCol)));
			if (currCol != W - 1)
				minPq.push( make_tuple( omurisu(currRow, currCol, currRow, currCol + 1), make_pair(currRow, currCol), make_pair(currRow, currCol + 1)));
		}
	}
	vector< pll > things;
	while (!minPq.empty()){
		ll edgeDist = get<0>(minPq.top());
		auto [r1, c1] = get<1>(minPq.top());
		auto [r2, c2] = get<2>(minPq.top());
		minPq.pop();
		
		if (us.join(r1, c1, r2, c2)) continue;
		ll maxDist = us.getMaxDist(r1, c1);
		if (edgeDist > maxDist - 1) continue;
		things.push_back( make_pair(edgeDist, maxDist - 1));
	}
	things.push_back( make_pair(MX, MX) ); sort(things.begin(), things.end());
	ll l = -5, r = -5;
	for (auto [i, j]: things){
		if (i > r){
			theLight.push_back( make_pair(l, r) );
			l = i, r = j;
		}
		else r = max(r, j);
	}
}

bool query(long long C){
	auto [l, r]= *prev(
		upper_bound(theLight.begin(), theLight.end(), make_pair(C, MX))
	);
	return l <= C && C <= r;
}
