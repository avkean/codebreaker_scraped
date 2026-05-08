#include <iostream>
#include <vector>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	int N,input;
	bool answer=true;
	cin >> N;
	vector<int> A;
	for(int i=0;i<(N+1)/2;i++){
		cin >> input;
		A.push_back(input);
	}
	for(int i=(N+1)/2;i<N;i++){
		cin >> input;
		A.push_back(input);
		if(A[i]!=A[N-i-1]){
			answer=false;
		}
	}
	if(answer==false){
		cout << -1;
	}
	else{
		for(int i=0;i<N;i++){
			cout << A[i] << " ";
		}
	}
}