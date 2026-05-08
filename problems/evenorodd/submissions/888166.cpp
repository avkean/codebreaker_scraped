#include <bits/stdc++.h>
using namespace std;

#define int long long

string evenodd(int num){
	if(num%2==0){
		return "Even";
	}
	else{
		return "Odd";
	}
}
																   
int32_t main(){
	int n;
	cin >> n;
	
	cout << evenodd(n);
}

