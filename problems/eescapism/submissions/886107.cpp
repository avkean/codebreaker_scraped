#include <bits/stdc++.h>
using namespace std;

long long N, k, eff = 0;
signed f(long long x){
	eff += x * (x + 1) / 2; 
	eff %= 1000000007;	
	return eff;
}
int main(){
    std::ios::sync_with_stdio(false); cin.tie(0);
    cin >> N;
    for (int i = 0; i < N; i++){
		cin >> k;
		f(k);
	}cout << eff;
}
