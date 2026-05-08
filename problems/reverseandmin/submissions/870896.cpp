#include <bits/stdc++.h>
#define int long long
using namespace std;




int n,q;

signed main(){
	cin.tie(0);
	cout.sync_with_stdio(false);
	
	
	string N, K;
	cin >> N >> K;
	string rev = K;
	reverse(rev.begin(), rev.end());
	if (stoll(K) > stoll(N)){
		cout << 0;
		return 0;
	}
	int n = stoll(N);
	int k = stoll(K);
	int re = stoll(rev);
	int counter = 0;
	for (int i = k; i <= n; i*=10){
		counter++;
	}
	if (re < k){
		cout << 0;
		return 0;
	}
	if (re != k){
		for (int i = re; i <= n; i*=10){
			counter++;
		}
	}
	cout << counter;
}
