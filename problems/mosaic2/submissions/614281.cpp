#include <bits/stdc++.h>
#include "mosaic2.h"
using namespace std;
#define pb push_back
#define sz(v) int(v.size())
using pi32 = pair<int,int>;
#define REP(i,a,b) for(int i=a;i<b;i++)
const int MAXN = 200'005;
const int SQRT = 16384;
 
std::vector<int> mosaic2(
    std::vector<int> X, std::vector<int> Y,
    std::vector<int> T, std::vector<int> B,
    std::vector<int> L, std::vector<int> R) {
	X.push_back(0);
	Y.push_back(0);
	int N = sz(X), Q = sz(T);
	std::vector<int> C(Q,1);
	for(int i=0;i<Q;i++)
		if(((B[i]-T[i])&1)||((R[i]-L[i])&1))
			C[i] = 0;
 
	for(auto &i: X)
		i = !i;
	for(auto &i: Y)
		i = !i;
 
	vector<int> preX = {0}, preY = {0};
	for(auto i: X)
		preX.push_back(i^preX.back());
	for(auto i: Y)
		preY.push_back(i^preY.back());
 
	vector<vector<vector<int>>> qryL(SQRT), qryT(SQRT);
	REP(i,0,Q) {
		if(T[i] == 0) {
			C[i] ^= (preX[R[i] + 1] ^ preX[L[i]]);
			T[i]++;
		}
		if(L[i] == 0) {
			C[i] ^= (preY[B[i] + 1] ^ preY[T[i]]);
			L[i]++;
		}
		qryT[(-T[i])&(SQRT-1)].pb({i,T[i],L[i]});
		qryT[(-T[i])&(SQRT-1)].pb({i,T[i],R[i]+1});
		qryT[(-B[i]-1)&(SQRT-1)].pb({i,B[i]+1,L[i]});
		qryT[(-B[i]-1)&(SQRT-1)].pb({i,B[i]+1,R[i]+1});
		qryL[(-L[i])&(SQRT-1)].pb({i,L[i],T[i]});
		qryL[(-L[i])&(SQRT-1)].pb({i,L[i],B[i]+1});
		qryL[(-R[i]-1)&(SQRT-1)].pb({i,R[i]+1,T[i]});
		qryL[(-R[i]-1)&(SQRT-1)].pb({i,R[i]+1,B[i]+1});
	}
 
	bitset<MAXN> bsL, bsT;
	REP(i,1,N) {
		bsL[i] = Y[i];
		bsT[i] = X[i];
	}
 
	REP(i,0,SQRT) {
		for(auto j: qryL[i])
			for(int k=0;k<MAXN;k+=SQRT)
				if(!(k&(j[1]-1))&&j[2]-k>=0)
					C[j[0]]^=bsL[j[2]-k];
		for(auto j: qryT[i])
			for(int k=0;k<MAXN;k+=SQRT)
				if(!(k&(j[1]-1))&&j[2]-k>=0)
					C[j[0]]^=bsT[j[2]-k];
		bsL ^= (bsL << 1);
		bsT ^= (bsT << 1);
	}
 
	return C;
}