#include <bits/stdc++.h>
using namespace std;
#define int long long

struct Fenwick {
	int n;
	vector<int> tree;
	
	Fenwick(int n){
		this -> n = n;
		tree.assign(n+1,0);
	}
	
	void update(int i,int value){
		for(; i<=n; i += i & -i)
			tree[i] += value;
	}
	
	int query(int i){
		int sum = 0;
		for(; i > 0;i -= i & -i)
			sum += tree[i];
		return sum;
	}	
	
	int range_query(int left,int right){
		return query(right) - query(left-1);
	}
	
};
int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	int N,M;
	cin >> N;
	Fenwick bits(N);
	for(int i=0;i<N;i++){
		int x;
		cin >> x;
		bits.update(i+1,x);
	}
	cin >> M;
	while(M--){
		int T,left,right;
		cin >> T >> left >> right;
		if(T){ 			//update			
			int current = bits.range_query(left,left);
			int delta = right - current;
			bits.update(left,delta);
		}else			//query
			cout << bits.range_query(left,right) << "\n";
	}
	
	return 0;
}
