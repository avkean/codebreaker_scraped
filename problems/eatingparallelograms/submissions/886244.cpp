#include <iostream>
#include <vector>
using namespace std;
int main(){
	long long N,input,max,answer;
	vector<long long> P,S;
	cin >> N;
	for(int i=0;i<N;i++){
		cin >> input;
		P.push_back(input);
	}
	max=0;
	for(int i=0;i<N;i++){
		cin >> input;
		S.push_back(input);
		if(input>max){
			max=input;
		}
	}
	answer=0;
	for(int i=0;i<N;i++){
		if(S[i]==max){
			if(P[i]>answer){
				answer=P[i];
			}
		}
	}
	for(int i=0;i<N;i++){
		if(S[i]!=max){
			answer+=P[i];
		}
	}
	cout << answer;
}