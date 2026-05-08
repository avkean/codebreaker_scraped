#include <bits/stdc++.h>
using namespace std;

long long N,K;
vector<long long> V1, V;
vector< tuple<long long,long long,long long> > V2, V3;

void dfs (long long x) {
	V1.push_back(x);
	if (x > 100000) {
		long long a = x/1000000, b = x/100000%10, c = x/10000%10;
		if (a > b && b < c) V2.emplace_back(x%N,a,x);
		else if (a < b && b > c) V3.emplace_back(x%N,a,x);
	}
	if (x < 10) {
		for (long long i = 0; i < 10; ++i) if (i != x) dfs(x*10+i);
	}
	else if (x%10 > x%100/10) {
		for (long long i = 0; i < x%10; ++i) if (x*10+i < 10000000) dfs(x*10+i);
	}
	else {
		for (long long i = x%10+1; i < 10; ++i) if (x*10+i < 10000000) dfs(x*10+i);
	}
}

int main() {
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	cin >> N >> K;
	for (long long i = 1; i < 10; ++i) dfs(i);
	sort(V1.begin(),V1.end()); sort(V2.begin(),V2.end()); sort(V3.begin(),V3.end());
	long long ans = -1;
	for (long long i = 0; i < V1.size() && K; ++i) if (V1[i] % N == 0) {
		K--;
		if (K == 0) ans = V1[i];
	}
	for (long long i = 0; i < V1.size() && K; ++i) {
		long long n = (N - V1[i] * 10000000 % N) % N;
		if (V1[i] < 10) {
			auto it1 = lower_bound(V2.begin(),V2.end(),make_tuple(n,V1[i]%10+1,-1));
			auto it2 = lower_bound(it1,V2.end(),make_tuple(n+1,-1,-1));
			auto it3 = lower_bound(V3.begin(),V3.end(),make_tuple(n,-1,-1));
			auto it4 = lower_bound(it3,V3.end(),make_tuple(n,V1[i]%10,-1));
			if (K > it2-it1+it4-it3) K -= it2-it1+it4-it3;
			else {
				for (auto it = it1; it != it2; ++it) V.push_back(get<2>(*it));
				for (auto it = it3; it != it4; ++it) V.push_back(get<2>(*it));
				sort(V.begin(),V.end());
				ans = V1[i] * 10000000 + V[K-1], K = 0;
			}
		}
		else if (V1[i]%10 < V1[i]%100/10) {
			auto it1 = lower_bound(V2.begin(),V2.end(),make_tuple(n,V1[i]%10+1,-1));
			auto it2 = lower_bound(it1,V2.end(),make_tuple(n+1,-1,-1));
			if (K > it2-it1) K -= it2-it1;
			else {
				for (auto it = it1; it != it2; ++it) V.push_back(get<2>(*it));
				sort(V.begin(),V.end());
				ans = V1[i] * 10000000 + V[K-1], K = 0;
			}
		}
		else {
			auto it1 = lower_bound(V3.begin(),V3.end(),make_tuple(n,-1,-1));
			auto it2 = lower_bound(it1,V3.end(),make_tuple(n,V1[i]%10,-1));
			if (K > it2-it1) K -= it2-it1;
			else {
				for (auto it = it1; it != it2; ++it) V.push_back(get<2>(*it));
				sort(V.begin(),V.end());
				ans = V1[i] * 10000000 + V[K-1], K = 0;
			}
		}
	}
	cout << ans;

	return 0;
}
