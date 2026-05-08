#include "onlineexam2.h"
#include <bits/stdc++.h>
using namespace std;
const int X = 9;
const int Q = (1 << X);
const int N = (X * (1 << X) + 2) / 2;
int start(int layer, int no) {
	if(layer == X-1)
		return 0;
	int fn = (layer == -1 ? 1 : (layer + 1) * (1 << layer) + 1);
	return start(layer + 1, no / 2) + (no & 1 ? fn : 0);
}
string exam(int n) {
	string qry[Q];
	qry[0] = string(N, 'N');
	qry[0][0] = 'Y';
	for(int i=0;i<X;i++) {
		int fi = (i * (1 << i) + 2) >> 1;
		int fn = 2 * fi + (1 << i) - 1;
		for(int j=0;j<(1<<i)-1;j++) {
			qry[j|(1<<i)] = qry[j];
			for(int k=0;k<fi;k++)
				if(qry[j][k] == 'Y')
					qry[j][k+fi] = 'Y';
				else
					qry[j|(1<<i)][k+fi] = 'Y';
			qry[j][2*fi+j] = 'Y';
		}
		qry[(1<<i)-1] = string(N, 'N');
		for(int k=fi;k<2*fi;k++)
			qry[(1<<i)-1][k] = 'Y';
		qry[(2<<i)-1] = string(N, 'N');
		for(int k=0;k<fn;k++)
			qry[(2<<i)-1][k] = 'Y';
	}
	int ans[Q];
	for(int i=0;i<Q;i++)
		ans[i] = query(qry[i]);
	for(int i=0;i<Q;i++) {
		int no = 0;
		for(auto j: qry[i])
			if(j == 'N')
				no++;
		ans[i] = (ans[Q-1] + ans[i] - no) / 2;
	}
	string key(N,0);
	for(int i=X;i--;)
		for(int j=0;j<Q;j+=(2<<i)) {
			int fi = (i * (1 << i) + 2) / 2;
			int no = start(i, j >> (i + 1));
			int m = ans[j+(1<<i)-1];
			for(int k=0;k<(1<<i)-1;k++) {
				int a = ans[j+k];
				int b = ans[j+k+(1<<i)];
				key[no + 2 * fi + k] = (a + b + m) & 1;
				ans[j+k] = (a + b - m) / 2;
				ans[j+k+(1<<i)] = (a - b + m) / 2;
			}
			for(int k=0;k<(1<<i)-1;k++)
				ans[j+(2<<i)-1] -= key[no + 2 * fi + k];
			ans[j+(1<<i)-1] = ans[j+(2<<i)-1] - m;
			ans[j+(2<<i)-1] = m;
		}
	for(int j=0;j<Q;j++) {
		int no = start(-1,j);
		key[no] = ans[j];
	}
	for(char &i : key)
		i = (i ? 'Y' : 'N');
	return key;
}