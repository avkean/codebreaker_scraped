#include <iostream>
#include <bits/stdc++.h>
#include <map>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unistd.h>     //required for usleep()
//#include "ballgame.h"
#include <cstdio>

using namespace std;

typedef long long ll;
typedef unsigned int uint;
typedef pair<ll, int> pil;
typedef vector<int> vi;
typedef long long ll;
typedef pair<ll,ll> pll;

const int S = 1007;

class Solution{
	public:
	ll N, M, ai, bi;
	char CH[6000], curr = 'R';
	vector< pll > adjLst[105]; pll nodes[105];
	queue< ll > q;
	
	
	void colorr(){
		cin >> N >> M;
		fill(CH, CH + M + 4, 'R');
		for (int i = 1; i <= M; i++){
			cin >> ai >> bi;
			adjLst[ai].push_back( {bi, i} );
			adjLst[bi].push_back( {ai, i} );
		}
		nodes[1] = {-1, 0}; q.push( 1 );
		while (!q.empty()){
			ll currNode = q.front(); q.pop();
			if (currNode == N) break;
			for (auto& [c, _]: adjLst[currNode]){
				if (nodes[c].first == -1) continue;
				nodes[c].first = -1, nodes[c].second = currNode;
				q.push( c );
			}
		}
		if (nodes[N].first != -1) {cout << "IMPOSSIBLE"; return;}
		
		ll lastNode = N, parent; 
		while (lastNode != 0){
			parent = nodes[ lastNode ].second;
			for (auto& [c, i]: adjLst[ parent ]){
				if (c == lastNode) CH[i] =  curr;
				else               CH[i] = (curr == 'R' ? 'B' : 'R');
			}
			curr = (curr == 'R' ? 'B' : 'R'), lastNode = parent;
		}
		for (int i = 1; i <= M; i++) cout << CH[i];
	}	
};


int main(){
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	Solution p;
	p.colorr();
}
