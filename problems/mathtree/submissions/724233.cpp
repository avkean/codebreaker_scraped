#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;
tuple<int,int,int> merge(tuple<int,int,int> x, tuple<int,int,int> y, char op) {
	auto [a, b, c] = x;
	auto [d, e, f] = y;
	if(a == -2)
		return y;
	if(d == -2)
		return x;
	if(op == '+') {
		if(a != -1 && d != -1)
			return {a,(0LL+b+c+d+e)%MOD,f};
		if(a != -1)
			return {a,(b+c)%MOD,e};
		if(d != -1)
			return {b,(d+e)%MOD,f};
		return {b,0,e};
	}
	if(op == '-') {
		if(a != -1 && d != -1)
			return {a,(0LL+MOD+b+c-d+e)%MOD,f};
		if(a != -1)
			return {a,(b+c)%MOD,(MOD-e)%MOD};
		if(d != -1)
			return {b,(e-d+MOD)%MOD,f};
		return {b,0,(MOD-e)%MOD};
	}
	if(a != -1 && d != -1)
		return {a,(1LL*c*d+b+e)%MOD,f};
	if(a != -1)
		return {a,b,1LL*c*e%MOD};
	if(d != -1)
		return {1LL*b*d%MOD,e,f};
	return {-1,1LL*b*e%MOD,-1};
}
int main() {
	int n, q;
	cin >> n >> q;
	vector<int> parIdx(n), jumpIdx(n), height(n);
	vector<tuple<int,int,int>> parVal(n), jumpValUp(n,{-2,-2,-2}), jumpValDown(n,{-2,-2,-2});
	vector<char> parLast(n), jumpLast(n);
	vector<vector<pair<int,char>>> adj(n);
	for(int i=0;i<n;i++) {
		int val;
		cin >> val;
		parVal[i] = {-1,val,-1};
	}
	for(int i=1;i<n;i++) {
		int u, v;
		char c;
		cin >> u >> v >> c;
		u--; v--;
		adj[u].push_back({v,c});
		adj[v].push_back({u,c});
	}
	auto dfs = [&adj,&parIdx,&jumpIdx,&height,&parVal,&jumpValUp,&jumpValDown,&parLast,&jumpLast](auto &self, int x, int p) -> void {
		for(auto [i, c]: adj[x])
			if(i != p) {
				parLast[i] = c;
				parIdx[i] = x;
				height[i] = height[x] + 1;
				if(height[x] + height[jumpIdx[jumpIdx[x]]] == 2 * height[jumpIdx[x]]) {
					jumpIdx[i] = jumpIdx[jumpIdx[x]];
					jumpLast[i] = (jumpIdx[x] == x ? c : jumpLast[jumpIdx[x]]);
					jumpValUp[i] = merge(merge(parVal[i],jumpValUp[x],c),jumpValUp[jumpIdx[x]],jumpLast[x]);
					jumpValDown[i] = merge(jumpValDown[jumpIdx[x]],merge(jumpValDown[x],parVal[i],c),jumpLast[x]);
				} else {
					jumpIdx[i] = x;
					jumpLast[i] = c;
					jumpValUp[i] = jumpValDown[i] = parVal[i];
				}
				self(self, i, x);
			}
	};
	dfs(dfs, 0, -1);
	auto qry = [&parIdx,&jumpIdx,&height,&parVal,&jumpValUp,&jumpValDown,&parLast,&jumpLast](int x, int y) {
		tuple<int,int,int> lft = {-2,-2,-2}, rgt = {-2,-2,-2};
		char opLft = '+', opRgt = '+';
		while(height[y] > height[x]) {
			if(height[jumpIdx[y]] < height[x]) {
				rgt = merge(parVal[y],rgt,opRgt);
				opRgt = parLast[y];
				y = parIdx[y];
			} else {
				rgt = merge(jumpValDown[y],rgt,opRgt);
				opRgt = jumpLast[y];
				y = jumpIdx[y];
			}
		}
		while(height[x] > height[y]) {
			if(height[jumpIdx[x]] < height[y]) {
				lft = merge(lft,parVal[x],opLft);
				opLft = parLast[x];
				x = parIdx[x];
			} else {
				lft = merge(lft,jumpValUp[x],opLft);
				opLft = jumpLast[x];
				x = jumpIdx[x];
			}
		}
		while(x != y) {
			if(jumpIdx[x] == jumpIdx[y]) {
				lft = merge(lft,parVal[x],opLft);
				opLft = parLast[x];
				rgt = merge(parVal[y],rgt,opRgt);
				opRgt = parLast[y];
				x = parIdx[x];
				y = parIdx[y];
			} else {
				lft = merge(lft,jumpValUp[x],opLft);
				opLft = jumpLast[x];
				rgt = merge(jumpValDown[y],rgt,opRgt);
				opRgt = jumpLast[y];
				x = jumpIdx[x];
				y = jumpIdx[y];
			}
		}
		return merge(merge(lft,parVal[x],opLft),rgt,opRgt);
	};
	while(q--) {
		int x, y;
		cin >> x >> y;
		x--; y--;
		auto [a, b, c] = qry(x, y);
		cout << (0LL + max(0,a) + b + max(0,c)) % MOD << "\n";
	}
}