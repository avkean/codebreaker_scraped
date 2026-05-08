#include <bits/stdc++.h>
using namespace std;
int a[400005];
int f[2][400005];
vector<int>c[400005];
int p[400005];
vector<int>k[400005];

int minimumInstructions(int N, int M, int K, vector <int> C, vector <int> A, vector <vector <int> > B) {
	for (int i = 1; i <= N; i++)
		a[i] = C[i - 1] + 1;
	for (int i = 1; i <= M; i++)
		for (int j = 0; j < (int)B[i - 1].size(); j++)
			c[B[i - 1][j] + 1].push_back(i);
	for (int i = 1; i <= N; i++)
		k[i] = c[a[i]];
	for (int i = N; i >= 1; i--) {
		for (int j = 0; j < (int)k[i].size(); j++) {
			int x = k[i][j] + 1;
			if (x > M)
				x = 1;
			f[i & 1][k[i][j]] = f[1 - (i & 1)][x] + 1;//f[i][j]=f[i+1][j+1]+1
			if (f[i & 1][k[i][j]] >= M)
				p[i] = 1;
		}
		for (int j = 0; j < (int)k[i + 1].size(); j++)
			f[1 - (i & 1)][k[i + 1][j]] = 0;
	}
	int ans = 0;
	for (int i = N - M + 1; i >= 1; i--) {
		if (!p[i])
			return -1;
		ans++;
		for (int j = max(i - M, 1); j < i; j++) {
			if (p[j]) {
				i = j + 1;
				break;
			}
		}
	}
	return ans;
}