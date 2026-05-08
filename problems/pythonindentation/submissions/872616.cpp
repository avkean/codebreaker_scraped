#include <algorithm>
#include <bitset>
#include <cassert>
#include <chrono>
#include <cmath>
#include <deque>
#include <iomanip>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <vector>
#include <tuple>
#include <cctype>
using namespace std;


int main() {
	cin.tie(0);ios_base::sync_with_stdio(0);
	// initialise n 
	int n;
	// get input
	cin >> n;
	// initialize vector of characters
	vector<char>v(n);
	// get input
	for (auto &x : v) {
		cin >> x;
	}
	// initialize 2d array dp[i][j] at the i-1th line with j levels of identation
	long long dp[n][n];
	// suffix sum 2dp array
	long long ssum[n][n];
	// set dp all to 0
	for (int i = 0; i < n; i ++) {
		for (int j = 0; j < n; j++) {
			dp[i][j] = 0;
			ssum[i][j] = 0;
		}
	}
	// dp[0][0] = 1
	dp[0][0] = 1;
	ssum[0][0] = 1;
	// run transitions (from i = 1 onwards)
	for (int i = 1; i < n; i++) {
		if (v[i-1] == 'f') {
			for (int j = 1; j < n; j++) {
				dp[i][j] = (dp[i-1][j-1])%1000000007;
			}
		} else {
			for (int j = 0; j < n; j++) {
				dp[i][j] = (ssum[i-1][j])%1000000007;
			}
			
		}
		for (int j = n-1; j >= 0; j--) {
			if (j == n-1) {
				ssum[i][j] = (dp[i][j])%1000000007;
			} else {
				ssum[i][j] = (ssum[i][j+1] + dp[i][j])%1000000007;
			}
		}
	}
	if (v[n-1] == 'f') {
		cout << 0;
	} else {
		cout << (ssum[n-1][0])%1000000007;
	}
 

    return 0;

}