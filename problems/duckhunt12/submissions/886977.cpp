#include <iostream>
using namespace std;
int main(){
	int N,X,Y,answer;
	cin >> N >> X >> Y;
	X--;
	Y=2*N-Y;
	answer=-1;
	for(int i=0;i<2*N;i++){
		if(X==Y||X+Y==2*N-1){
			answer=i;
			break;
		}
		else{
			X+=1;
			Y+=2;
			X%=(2*N);
			Y%=(2*N);
		}
	}
	cout << answer;
}