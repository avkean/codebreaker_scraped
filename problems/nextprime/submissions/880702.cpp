#include <iostream>
#include <cmath>
using namespace std;
bool isprime(int num){
	if(num < 2)return false;
	else{
		for(int i = 2;i <= sqrt(num);i++){
			if(num%i == 0)return false;
		}
	}
	return true;
}
int main(){
	ios_base::sync_with_stdio(false);
	long long x;
	cin >> x;
	for(long long i = x;;i++){
		if(isprime(i) and i >= x){
			cout << i;
			break;
		}
	}
}