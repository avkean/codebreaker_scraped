#include <bits/stdc++.h>
using namespace std;
#define int long long

struct Fenwick {
	int n;
	vector<int> tree1,tree2;
	
	Fenwick(int n){
		this -> n = n;
		tree1.assign(n+1,0);
		tree2.assign(n+1,0);
	}
	
	void update(vector<int>& tree,int i,int value){
		for(; i<=n; i += i & -i)
			tree[i] += value;
	}
	
	void range_update(int left,int right,int value){
		update(tree1,left,value);
		update(tree1,right+1,-value);
		
		update(tree2,left,value*(left-1));
		update(tree2,right+1,-value*right);
		
	}
	
	int query(const vector<int>& tree, int i){
		int sum = 0;
		for(; i > 0;i -= i & -i)
			sum += tree[i];
		return sum;
	}	
	
	int range_query(int left,int right){
		return prefix(right) - prefix(left-1);
	}
	
	int prefix(int i){
		return i * query(tree1, i) - query(tree2, i);
	}
};
int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	int N,M;
	cin >> N;
	Fenwick bits(N);
	for(int i=1;i<=N;i++){
		int x;
		cin >> x;
		bits.range_update(i,i,x);
	}
	cin >> M;
	while(M--){
		int T,left,right,add;
		cin >> T >> left >> right;
		if(T){ 			//update			
			cin >> add;
			bits.range_update(left+1,right+1,add);
		}else			//query
			cout << bits.range_query(left+1,right+1) << "\n";
	}
	
	return 0;
}
