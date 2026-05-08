#include <iostream>
#include <vector>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	long long N,input,area,answer;
	vector<long long> A,B;
	cin >> N;
	for(int i=0;i<N;i++){
		cin >> input;
		A.push_back(input);
	}
	for(int i=0;i<N;i++){
		cin >> input;
		B.push_back(input);
	}
	answer=0;
	for(int i=0;i<N;i++){
		for(int j=i;j<N;j++){
			area=A[i]*B[j]-A[j]*B[i];
			if(area<0){
				area=-area;
			}
			if(area>answer){
				answer=area;
			}
		}
	}
	if(answer==0){
		cout << -1;
	}
	else{
		cout << answer;
	}
}