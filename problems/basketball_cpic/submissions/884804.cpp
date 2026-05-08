#include <iostream>
using namespace std;
int main(){
	int N,S,answer;
	answer=0;
	cin >> N;
	for(int i=0;i<N;i++){
		cin >> S;
		if(S%2==0){
			answer++;
		}
	}
	cout << answer;
}