#include <bits/stdc++.h>
using namespace std;
long long mul(long long a, long long b, long long p) {return __int128(a) * b % p;}
long long exp(long long a, long long b, long long p) {
	if(!b)
		return 1;
	return mul(exp(mul(a,a,p),b/2,p),b&1?a:1,p);
}
long long ord(long long x, long long p) {
	pair<long long,int> last[1<<20];
	long long cur = 1;
	for(int i=0;i<(1<<20);i++) {
		last[i] = {cur, i};
		cur = mul(cur, x, p);
		if(cur == 1)
			return i + 1;
	}
	sort(last, last + (1 << 20));
	x = cur;
	for(int i=1;i<(1<<20);i++) {
		auto it = lower_bound(last, last + (1 << 20), make_pair(exp(cur, p - 2, p), 0));
		if(it != last + (1 << 20) && mul(it->first, cur, p) == 1)
			return it->second + (1LL << 20) * i;
		cur = mul(cur, x, p);
	}
	assert(0);
}
int main() {
	string n; long long m, p;
	cin >> n >> m >> p;
	long long l = ord(3 * (p + 1) / 2, p);
	cout << (exp(2, m, 998'244'353) * 2LL + exp(2, m - (m / l), 998'244'353) + 998'244'350) % 998'244'353;
}