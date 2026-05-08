#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main(void) {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	int n,reg=0,i=0; cin >> n;
	stack<int> arr;
	vector<pair<string,int>> brr(n);
	for (int i=0; i<n; i++) {
		cin >> brr[i].first;
		if (brr[i].first=="IFZERO" or brr[i].first=="PUSH") cin >> brr[i].second;
	}
	while (i<n) {
		string g=brr[i].first;
		if (g=="DONE") {
			cout << arr.top() << "\n";
			return 0;
		}
		else if (g=="STORE") {
			reg=arr.top();
			arr.pop();
		}
		else if (g=="LOAD") {
			arr.push(reg);
		}
		else if (g=="PLUS") {
			int topush = arr.top();
			arr.pop();
			topush+=arr.top();
			arr.pop();
			arr.push(topush);
		}
		else if (g=="TIMES") {
			int topush = arr.top();
			arr.pop();
			topush*=arr.top();
			arr.pop();
			arr.push(topush);
		}
		else if (g=="IFZERO") {
			int haha = brr[i].second;
			if (arr.top()==0) {
				i = haha-1;
			}
			arr.pop();
		}
		else if (g=="PUSH") {
			arr.push(brr[i].second);
		}
		i++;
	}
}
