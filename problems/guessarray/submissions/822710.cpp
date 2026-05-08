#include "guessarray.h"
#include <bits/stdc++.h>
using namespace std;

void doProblem(int n,int k,int q, int ans[]){
    for(int i = 0; i < n-1; i++) {
		map<int, int> mp;
		while (true) {
			int t = query(i, i);
			mp[t]++;
			if (mp[t] == 3500/n) {
				ans[i] = t;
				break;
			}
		}
	}
	ans[n-1] = n * (n-1) / 2 - accumulate(ans, ans+n-1, 0);
}