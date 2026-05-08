#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int N;
	cin >> N;
	vector<int> A(N+1),B(N+1),preA(N+1),preB(N+1);
	cin >> A[0];
	preA[0] = A[0];
	for(int i = 1; i<N;i++){
		cin >> A[i];
		preA[i] = preA[i-1] + A[i];
	}
	cin >> B[0];
	preB[0] = B[0];
	for(int i = 1; i<N;i++){
		cin >> B[i];
		preB[i] = preB[i-1] + B[i];
	}
	for(int i = 0;i<N;i++){
		cout << preA[i] + preB[i] << " ";
	}
	for(int i = N;i<=2*N-2;i++){
		cout << preA[N-1] - preA[i-N] + preB[N-1] - preB[i-N] << " ";
	}
	
	
	
	return 0;
	
	
}