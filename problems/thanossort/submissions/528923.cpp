#include <iostream>
#include <algorithm>
#include <bits/stdc++.h>
#include <cmath>
#include <map>
#include <vector>


using namespace std;
#include "thanossort.h"
typedef long long ll;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
int currInd = -1, N, res = 1;
void helper(int l, int r){
	if (res >= (r - l + 1) || currInd >= r) return;
	int mid = (l + r) >> 1;
	
	if (currInd >= l){
		helper(mid + 1, r);
	}
	else {
		int prev = -1, curr;
		for (int i = l, s = 1; i <= r; i++, s++){
			curr = nextInt(); currInd++;
			if (prev > curr) break;
			
			prev = curr;
			if (s == (res << 1))
				res <<= 1;
		}
		helper(l, mid); helper(mid + 1, r);
	}
}
int thanosSort(int n){
	N = n;
    helper(0, N - 1);
    return res;
}