#include <iostream>
#include <vector>
#define int long long

using namespace std;

signed main(){
	int N, M;
	cin >> N >> M;
	vector<int> a(N);
	for (int i=0;i<N;i++){
		cin >> a[i];
	}
	for (int i=0;i<M;i++){
	    int q;
		cin >> q;
		a.push_back(q);
	}
	for (auto it : a){
		cout << it << " ";
	}
}