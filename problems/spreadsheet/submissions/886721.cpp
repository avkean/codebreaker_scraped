#include <iostream>
using namespace std;
int main(){
	long long N,P,K;
	cin >> N >> P >> K;
	if(K<0){
		K=0-K;
	}
	if(K==0){
		cout << 0;
	}
	else if((K-1)/P+1>N){
		cout << -1;
	}
	else{
		cout << (K-1)/P+1;
	}
}