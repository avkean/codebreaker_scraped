#include <bits/stdc++.h>
using namespace std;

const long long M = 1000000007;

struct matrix {
	long long arr[3][3];
	
	matrix (long long n) {
		memset(arr, 0, sizeof arr);
		for(int i=0; i<3; i++) arr[i][i] = n;
	}
	
	matrix operator*(matrix oth) {
		matrix res(0);
		for(int i=0; i<3; i++) {
			for(int j=0; j<3; j++) {
				for(int k=0; k<3; k++) {
					res.arr[i][j] += arr[i][k] * oth.arr[k][j]%M;
					res.arr[i][j] %= M;
				}
			}
		}
		return res;
	}
};

matrix qexp(matrix a, long long b) {
	if(b==0) return matrix(1);
	if(b%2) return a*qexp(a, b-1);
	matrix half = qexp(a, b/2);
	return half*half;
}


int main() {
	long long n;
	cin >> n;
	
	matrix m(0);
	m.arr[0][0] = 2, m.arr[0][2] = 1;
	m.arr[1][0] = 1;
	m.arr[2][1] = 1;

	matrix res = qexp(m, n);
	
	/*
	for(int i=0; i<3; i++) {
		for(int j=0; j<3; j++) cout << res.arr[i][j] << ' ';
		cout << '\n';
	}*/
	
	cout << (2*res.arr[2][0] + res.arr[2][1] + res.arr[2][2])%M;
}
