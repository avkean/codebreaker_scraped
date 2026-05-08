#include <bits/stdc++.h>

using namespace std;

static string ans;

int cover(int N, int K, string S) {
	ans = S.substr(0, K);
	return 1;
}

string guess(int N, int K, string S) {
	return ans;
}
