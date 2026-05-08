#include <bits/stdc++.h>
using namespace std;

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);	cout.tie(0);
	long long n;	cin >> n;
	vector<long long> v(n);
	vector<long long> v1(n);
	vector<long long> v2(n);
	for(long long i = 0; i < n; i++){
		cin >> v[i];
		v1[i] = v[i] >> 15;
		v2[i] = v[i] & 32767;
	}
	map<vector<long long>, long long> m2;
	for(long long i = 0; i < 32768; i++){
		vector<long long> d(n-1);
		for(long long j = 0; j < n-1; j++){
			d[j] = __builtin_popcountll(v2[j+1]^i) - __builtin_popcountll(v2[j]^i);
		}
		m2[d] = i;
	}
	for(long long i = 0; i < 32768; i++){
		vector<long long> t(n-1);
		for(long long j = 0; j < n-1; j++){
			t[j] = -(__builtin_popcountll(v1[j+1]^i) - __builtin_popcountll(v1[j]^i));
		}
		auto it = m2.find(t);
		if(it != m2.end()){
			cout << ((i << 15) + it->second);
			return 0;
		}
	}
	cout << -1;
	return 0;
}
