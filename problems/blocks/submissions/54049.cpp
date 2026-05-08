#include "blocks.h"

int findmrb(int N) {
	auto check = [N](int x) -> bool {
		return x == N || question(x) + x == N;
	};
	
	int n = N, res = N;
	
	for (int i = 2; i <= n; i++) {
		if (n % i) continue ;
		int cnt = 0;
		while (n % i == 0) n /= i, cnt++;
		
		int l = 0, r = cnt, ans = 0;
		while (l <= r) {
			int mid = (l + r) / 2;
			int len = N;
			for (int j = 1; j <= mid; j++) len /= i;
			if (check(len)) {
				l = mid + 1;
				ans = mid;
			} else {
				r = mid - 1;
			}
		}
		while (ans--) res /= i;
	}
	
	return N / res;
}