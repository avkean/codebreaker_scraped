#include <iostream>
#include <vector>
using namespace std;
int main(){
	long long N,D,input,answer0,answer1,fuel;
	vector<int> M;
	cin >> N >> D;
	for(int i=0;i<N;i++){
		cin >> input;
		M.push_back(input);
	}
	answer0=0;
	fuel=0;
	while(true){
		if(answer0<N){
			fuel+=M[answer0];
			if(fuel>=D){
				fuel-=D;
				answer0+=2;
			}
			else{
				break;
			}
		}
		else{
			answer0+=(fuel/D)*2;
			break;
		}
	}
	answer1=1;
	fuel=0;
	while(true){
		if(answer1<N){
			fuel+=M[answer1];
			if(fuel>=D){
				fuel-=D;
				answer1+=2;
			}
			else{
				break;
			}
		}
		else{
			answer1+=(fuel/D)*2;
			break;
		}
	}
	if(answer0>answer1){
		cout << answer0;
	}
	else{
		cout << answer1;
	}
}