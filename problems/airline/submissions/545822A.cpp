#include <bits/stdc++.h>
#define pii pair<int, int>
#define ti3 tuple<int, int, int>
#define ti4 tuple<int, int, int, int>
//#define int long long
// When you get further one step, two steps; I'll take three steps forward, to get the two of us closer.  ~ Hyojung, One Step, Two Steps
using namespace std;
void InitG( int V, int U );
void MakeG( int pos, int C, int D );

vector<pii> edges;
void Alice( int N, int M, int A[], int B[] ){
	for (int i = 0; i < M; i++){
	    edges.push_back({A[i], B[i]});
	}
	InitG(N, 0);
}

void InitMap( int N, int M );
void MakeMap( int A, int B );
void Bob( int V, int U, int C[], int D[] ){
    int N = V;
	InitMap(N, edges.size());
	for (auto [a, b] : edges){
	    MakeMap(a, b);
	}
}