#include <bits/stdc++.h>
using namespace std;
#include "blocks.h"
//#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int findmrb(int N) {
	int ans = 1;
	int tmp = N;
	for(int i = 2; i<= N; i++){
		int cnt = 0;
		while(tmp % i == 0)tmp /= i, cnt++;
		int lo = 1, hi = cnt, brr = 1;
		while(lo <= hi){
			int mid = (lo + hi) >> 1;
			int aaa = 1;
			for(int j = 1; j <= mid; j++)aaa *= i;
			if(question(N / aaa) == N - N / aaa)lo = mid + 1, brr = aaa;
			else hi = mid - 1;
		}
		ans *= brr;
	}
	return ans;
}
