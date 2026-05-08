#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, c;
vector<vector<int>>paths;

vector<int>leftsums;
vector<int>rightsums;

signed main(){
	cin >> n >> c;
	int total = (n*(n+1))/2;
	if (total < c){
		cout << -1;
		return 0;
	}
	int diff;
	int sum = 0;
	int right = 0, left = 0;
	while (true){
		if (sum < c){
			if (right < n){
				sum += right + 1;
				right++;
			}else break;
		}else if (sum > c){
			if (left < n){
				sum -= left + 1;
				left++;
			}
		}else break;
	}
	if (sum == c){
		cout << 1;
	}else cout << 2;
}