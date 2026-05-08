#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main(){
	int n, m, aa=0, bb=0;
	std::cin >> n >> m;
	std::vector <int> a(n+1), b(n+1), psum(n+1, 0);
	set<pair<int, int>> st;
	for(int i=1; i<=n; i++){
		std::cin >> a[i];
		aa+=a[i];
		st.insert({a[i], i});
	}
	for(int i=1; i<=n; i++){
		std::cin >> b[i];
		bb+=b[i];
	}
	
	if(aa<=bb) std::cout << st.begin()->second << "\n";
	else std::cout << (--st.end())->second << "\n";
	
	
	
	while(m--){
		int t, x, y;
		std::cin >> t >> x >> y;//y is value of index x
		if(t==1){
			aa+=y-a[x];
			st.erase(st.find({a[x], x}));
			a[x]=y;
			st.insert({a[x], x});
		}
		else if(t==2){
			bb+=y-b[x];
			b[x]=y;
		}
		
		if(aa<=bb) std::cout << st.begin()->second << "\n";
		else std::cout << (--st.end())->second << "\n";
		
	}
}
