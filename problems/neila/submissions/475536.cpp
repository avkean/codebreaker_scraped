#include <bits/stdc++.h>
using namespace std;
#define int long long

int N, K;

vector<int> pwrs;
bool yes[10000005];
int expo(int a, int b){
	if(b == 0) return 0LL;
	if(b == 1) return a;
	int ret = expo(a, b/2);
	if(ret > 10000000) return -1;
	if(ret == -1) return -1;
	if (b % 2) return ret * ret * a;
	else return ret *ret;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> K;
	if(N == 1) {
		cout << 1;
		return 0;
	}
	assert(K != 1);
    for(int a=2; a<100000; a++){
		int p = expo(a, K);
		if(p == -1) break;
		pwrs.push_back(p);
	}
	int l = (int)pwrs.size();
	for(int a=0; a<l; a++){
		for(int b=pwrs[a]; b<=10000000; b+=pwrs[a]){
			yes[b] = true;
		}
	}
	int cnt= 0;
	for(int a=1; a<=10000000; a++){
		if(yes[a]) continue;
		cnt++;
		if(cnt == N) cout << a;
	}
}
