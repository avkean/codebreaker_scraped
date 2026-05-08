#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
#include <immintrin.h>
#include "chimera.h"
using namespace std;

// IF YOU ARE ON REPLIT, JUST COMMENT IT OUT ALWAYS.
// Uncomment this line for testing on YOUR OWN COMPUTER.
// Comment this line out before submitting.
//#include "grader.cpp"

//You may create global variables here that can be accessed by both functions.
const int MAXA = 1000, MAXN = 40001;
int16_t a[MAXN][MAXA];

void initialise(int N, int Q, vector<int> A){
	//Anything that needs to be done before queries happen.
	//You may modify global variables, for example.
	fill(a[0], a[0]+MAXA, SHRT_MIN);
	for(int i=1; i<=N; i++){
		for(int j=0; j<MAXA; j++){
			a[i][j] = a[i-1][j];
		}
		a[i][A[i-1]-1]++;
	}
}

int query(int L, int R){
	//Return the answer for a query [L, R].
	R++;
	int ans = 0;
	for(int i=0; i<MAXA; i++){
		ans += (a[R][i] > a[L][i]);
	}
	return ans;
}
