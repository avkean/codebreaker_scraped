#include <iostream>
using namespace std;
int main(){
	long long current,prev,N,M,answer;
	cin >> N >> M;
	prev=1;
	answer=0;
	for(int i=0;i<M;i++){
		cin >> current;
		if(current>prev){
			answer+=(current-prev);
		}
		else{
			answer+=(prev-current);
		}
		prev=current;
	}
	answer+=(N-prev);
	cout << answer;
}