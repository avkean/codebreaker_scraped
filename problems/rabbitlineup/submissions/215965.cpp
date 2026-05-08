#include <bits/stdc++.h>
using namespace std;
long long a,b,c,d,e;
vector<long long> base;
vector<long long> rec(long long x){
	if(x==1){
		return base;
	}
	vector<long long> haha=rec(x/2),hehe;
	for(int i=0; i<e; i++){
		long long add=0;
		for(int j=0; j<e; j++){
			add+=haha[(j+i)%e]*haha[(e-j)%e]%1000000007;
			add%=1000000007;
		}
		hehe.push_back(add);
	}
	if(x%2){
		vector<long long> hoho;
		for(int i=0; i<e; i++){
			long long add=0;
			for(int j=0; j<e; j++){
				add+=hehe[(j+i)%e]*base[(e-j)%e]%1000000007;
				add%=1000000007;
			}
			hoho.push_back(add);
		}
		return hoho;
	}
	return hehe;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> a >> b >> c >> d >> e;
	for(int i=0; i<e; i++){
		base.push_back((b/e+(b%e>=i ? 1:0))-((a-1)/e+((a-1)%e>=i ? 1:0)));
	}
	cout << rec(c)[d];
}
