#include <bits/stdc++.h>
#define int long long
using namespace std;

int32_t main(){
	int n,m, p=100000000000000000, np=100000000000000000; cin>>n>>m;
	for(int i=0; i<n; i++){
		int a,b; cin>>a>>b;
		if(a == 0){if(b < np){np=b;}}
		else{if(b < p){p=b;}}
		}
	if(p <= m and p != 100000000000000000 and n != 0){cout<<"Pan will buy a laptop made by Papple that will cost him "<<p<<'.';}
	else if(np <= m and np != 100000000000000000){cout<<"Pan will buy a laptop not made by Papple that will cost him "<<np<<'.';}
	else{cout<<"NA";}
	}
