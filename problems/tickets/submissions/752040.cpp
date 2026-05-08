#include "tickets.h"
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cassert>
#define debug(x) if(0) cout << #x << " is " << x << endl;
#define int long long 
using namespace std;
const int maxN = 1505;
int X[maxN][maxN];
int Y[maxN][maxN]; //actl guys
int Z[maxN][maxN]; //diffs
struct dat{
	int i, j;
	dat(int I, int J){
		i = I;
		j = J;
	}
	bool operator<(const dat &other) const {
		return Z[i][j] < Z[other.i][other.j];
	}
};
int add[maxN];
bool cmp(int x, int y){
	return add[x] < add[y];
}
int find_maximum(int32_t k, std::vector<std::vector<int32_t>> x) {
	int K = k;
	int N = x.size();
	int M = x[0].size();
	for(int i=0;i<N;i++){
		for(int j=0;j<M;j++) X[i][j] = x[i][j];
	}
	for(int i=0;i<N;i++){
		int cur = 0;
		for(int j=0;j<K;j++){
			cur -= X[i][j];
		}
		for(int j=0;j<=K;j++){
			Y[i][j] = cur;
			if(j != K){
				cur += X[i][K-1-j];
				cur += X[i][M-1-j];
			}
		}
		Y[i][K+1] = cur;
		for(int j=0;j<=K;j++) Z[i][j] = Y[i][j+1] - Y[i][j];
	}
	int num = N * K / 2;
	priority_queue<dat> pq;
	for(int i=0;i<N;i++){
		pq.push({i, 0});
	} 
	for(int i=0;i<num;i++){
		auto x = pq.top();
		x.j++;
		pq.pop();
		pq.push(x);
	}
	int st[N];
	int e[N];
	for(int i=0;i<N;i++){
		st[i] = 0;
		e[i] = M-1;
	}
	int res2 = 0;
	while(!pq.empty()){
		auto ele = pq.top();
		debug(ele.i)
		debug(ele.j)
		add[ele.i] = ele.j;
		res2 += Y[ele.i][ele.j];
		debug(Y[ele.i][ele.j])
		pq.pop();
	}
	vector<int> V;
	for(int i=0;i<N;i++) V.push_back(i);
	int res = 0;
	vector<vector<int32_t>> S;
	vector<int32_t> v(M, -1);
	for(int i=0;i<N;i++) S.push_back(v);
	for(int i=0;i<K;i++){
		sort(V.begin(), V.end(), cmp);
		for(int j=0;j<N/2;j++){
			int g = V[j];
			res -= X[g][st[g]];
			S[g][st[g]] = i;
			st[g]++;
		}
		for(int j=N/2;j<N;j++){
			int g = V[j];
			res += X[g][e[g]];
			S[g][e[g]] = i;
			e[g]--;
			add[g]--;
		}
	}
	allocate_tickets(S);
	debug(res)
	debug(res2)
	return res;
}
