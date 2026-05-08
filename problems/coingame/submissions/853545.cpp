#include <iostream>
using namespace std;
int main(){
	long long N;
	cin >> N;
	if(N%2==1){
		cout << (N-1)*(N-1)/4-1;
	}
	if(N%4==2){
		cout << -1;
	}
	if(N%4==0){
		cout << 0;
	}
}