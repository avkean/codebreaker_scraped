#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
	vector<pair<int,int>> j(n);
    for (int i = 0; i < n; i++){
    cin >> j[i].first;
    }
    for (int i = 0; i < n; i++){
       cin >> j[i].second;
    }
	sort(j.begin(), j.end(), [](auto& a, auto& b) {
		
        return a.second > b.second;
    });
	long long total = 0;
    for (int d = 0; d < n; d++){
		
        total += j[d].first + (long long)d * j[d].second;
	}
    cout << total << endl;
}