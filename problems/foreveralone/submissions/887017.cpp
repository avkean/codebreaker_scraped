#include <bits/stdc++.h>
using namespace std;

int main(){
	int n,m; cin>>n>>m;
	set<int> cats;
	for(int i=0; i<m; i++){
		int a,b; cin>>a>>b;
		if(!(a==b)){
			cats.insert(a);
			cats.insert(b);
			}
		}
	cout<<n-cats.size();
	}
