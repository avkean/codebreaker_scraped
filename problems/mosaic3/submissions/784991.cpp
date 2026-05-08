#include "mosaic3.h"
#include <bits/stdc++.h>
using namespace std;

std::vector<int> mosaic3(std::vector<int> X, std::vector<int> Y, std::vector<int> P,
                               std::vector<int> R, std::vector<int> C) {
	int N = X.size();
	int Q = R.size();
	vector<int> H(N), J(N);
	for(int i=1;i<N;i++) {
		H[i] = H[P[i]] + 1;
		J[i] = (H[J[J[P[i]]]] + H[P[i]] == H[J[P[i]]]*2?J[J[P[i]]]:P[i]);
	}
	auto lift = [&P,&H,&J](int x, int t) {
		while(H[x] > t)
			x = (H[J[x]] < t ? P[x] : J[x]);
		return x;
	};
	array<vector<int>,8> gridX, gridY;
	gridX[1] = X;
	gridY[1] = Y;
	for(int i=2;i<8;i++) {
		gridX[i].resize(N);
		gridY[i].resize(N);
		gridX[i][0] = i&1;
		for(int j=1;j<N;j++)
			gridX[i][j] = !(gridX[i>>1][j] || gridX[i][P[j]]);
		gridY[i][0] = i&1;
		for(int j=1;j<N;j++)
			gridY[i][j] = !(gridY[i>>1][j] || gridY[i][P[j]]);
	}
	vector<int> A(Q);
	for(int i=0;i<Q;i++) {
		int D = max(0, min(H[R[i]], H[C[i]]) - 2);
		R[i] = lift(R[i], H[R[i]] - D);
		C[i] = lift(C[i], H[C[i]] - D);
		if(H[R[i]] <= 2) {
			int pos = 0, cnt = 0;
			for(;R[i];R[i]=P[R[i]],cnt++)
				pos |= (Y[R[i]] << cnt);
			pos |= (1 << cnt);
			A[i] = gridX[pos][C[i]];
		} else {
			int pos = 0, cnt = 0;
			for(;C[i];C[i]=P[C[i]],cnt++)
				pos |= (X[C[i]] << cnt);
			pos |= (1 << cnt);
			A[i] = gridY[pos][R[i]];
		}
	}
	return A;
}