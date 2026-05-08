#include <iostream>
#include <bits/stdc++.h>
#include <map>
#include <vector>
#include <cmath>
//this set seems quite interesting 
using namespace std;

typedef long long ll;
typedef unsigned int uint;
typedef pair<ll, int> pil;
typedef vector<int> vi;
typedef long long ll;
typedef pair<ll,ll> pll;
typedef tuple<ll,ll,ll> tl3;

const ll MOD = 998244353;
class Solution {
    public: 
    ll N, res2 = -1; 
    vector<pll> floors;
    vector<ll> DP;
    void stories(){
		cin >> N;
		DP.resize(N, -1); floors.resize(N, {}); DP[0] = 0;
		for (int i = 0; i < N; i++) cin >> floors[i].first;
		for (int i = 0; i < N; i++) cin >> floors[i].second;
		for (int i = 0; i < N - 1; i++){
			if (DP[i] == -1) continue;
			auto [energy, skip] = floors[i];
			if (i + skip + 1 < N)
				DP[i + skip + 1] = max(DP[i + skip + 1], DP[i] + energy - skip - 1);

			DP[i + 1] = max(DP[i + 1], DP[i] - 1);
		}	
		if (DP[N - 1] == -1 && res2 == -1) cout << "-1\n";
		else                               cout << max(DP[N - 1] + floors[N - 1].first, res2) << '\n';	
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    Solution q; 
	q.stories();
} 
