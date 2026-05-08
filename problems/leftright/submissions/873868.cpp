#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1000000;
#define endl '\n'
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	int q;
	cin >> q;
	deque<int> dq1,dq2;
	while(q--){
		int t;
		cin >> t;
		if(t == 2){
			swap(dq1,dq2);
		}else{
			int x;
			cin >> x;
			dq2.push_back(x);
		}
		while(dq2.size() > dq1.size()){
			dq1.push_back(dq2.front());
			dq2.pop_front();
		}
	}
	while(!dq1.empty()){
		cout << dq1.front() << ' ';
		dq1.pop_front();
	}
	while(!dq2.empty()){
		cout << dq2.front() << ' ';
		dq2.pop_front();
	}
}
