#include <bits/stdc++.h>
#define int long long 
using namespace std;

signed main(){
	int n;
	cin >> n;
	for(int i = 0; i < n; i++){
		int a, b;
		cin >> a >> b;
		if(a > b){
			if(a % 2 == 0){
				cout << (a*a) - (b-1) << "\n";
			}
			else if(a % 2 == 1){
				cout << (a-1) * (a-1) + b << "\n";
			}
		}
		else if(a < b){
			if(b % 2 == 1){
				cout << (b*b) - (a-1) << "\n";
			}
			else if(b % 2 == 0){
				cout << (b-1) * (b-1) + a << "\n";
			}
		}
		else if(a == b){
			cout << (a*b) - (a-1) << "\n";
		}
	}
}