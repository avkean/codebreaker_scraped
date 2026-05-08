#include <bits/stdc++.h>
using namespace std;

signed main(void) {
	long long m,k; cin >> m >> k;
	string x; cin >> x;
	deque<int> arr;
	for (long long i=0; i<m; i++) {
		arr.push_back(i);
	}
	for(char& c : x) {
		if (c=='A') {
			arr.push_back(arr[0]);
			arr.pop_front();
		}
		else if (c=='B') {
			int g=arr.front();
			arr.pop_front();
			arr.push_back(arr.front());
			arr.pop_front();
			arr.push_front(g);
		}
		else {
			break;
		}
	}
	cout << arr[k-1] << ' ' << arr[k] << ' ' << arr[k+1];
}
