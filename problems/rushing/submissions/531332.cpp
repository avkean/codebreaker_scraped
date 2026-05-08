#include <iostream>
#include <bits/stdc++.h>
#include <map>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unistd.h> //usleep(1000000) for 1 second
#include <cstdio>
#include <random>

using namespace std;

typedef long long ll;
typedef unsigned int uint;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef tuple<ll,ll,ll> tll;
typedef tuple<int,int,int> tii;

const int S = 50010, BLK = 700; //CHANGE

class Solution{
	public:
	ll N, M, W, L, I, X, Z, 
	   Ai, Bi, Wi,
	   DP[S][16];
	vector<pll> adjLst[S];
	priority_queue< tll, vector<tll>, greater<tll> > minPq;
	void thin(){
		cin >> N >> M >> W;
		for (int i = 1; i < 16; i++){
			for (int j = 0; j < S; j++) DP[j][i] = LLONG_MAX;
		}
		cin >> L >> I >> X >> Z;
		for (int i = 0; i < M; i++){
			cin >> Ai >> Bi >> Wi;
			adjLst[Ai].push_back( make_pair(Bi, Wi) );
			adjLst[Bi].push_back( make_pair(Ai, Wi) );	
		}
		minPq.push( make_tuple(0, L, 1) ); DP[L][1] = 0;
		minPq.push( make_tuple(0, I, 2) ); DP[I][2] = 0;
		minPq.push( make_tuple(0, X, 4) ); DP[X][4] = 0;
		minPq.push( make_tuple(0, Z, 8) ); DP[Z][8] = 0;
		assert((1 & 2) == 0);
		while (!minPq.empty()){
			auto [currDist, currNode, cars] = minPq.top(); minPq.pop();
			
			if (currDist > DP[currNode][cars]) continue; //discard if reached before
			
			
			if (currNode == 1 && cars == 15){cout << currDist << '\n'; break;} //all present 
			
			for (int i = 1; i < 16; i++){
				int newCar = i | cars; //join the cars
				if (DP[currNode][i] > currDist || ((i & cars) != 0) ) continue; //the other car reached yet
				if (DP[currNode][newCar] > currDist){ //shorter path found? skip
					minPq.push( make_tuple(currDist, currNode, newCar) );
					DP[currNode][newCar] = currDist;
				}
			}
			
			for (auto& [newNode, weight]: adjLst[currNode]){
				ll newDist = currDist + (weight * ((cars & 1) ? 1 : W));
				
				if (newDist >= DP[newNode][cars]) continue; //shorter path found? skip
				
				minPq.push( make_tuple(newDist, newNode, cars) );
				DP[newNode][cars] = newDist;
				
			}
			
		}
		
		
		
	}
};


int main(){
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);

	Solution p;
	p.thin();
}
