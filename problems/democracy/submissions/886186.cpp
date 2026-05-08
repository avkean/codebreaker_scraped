#include <iostream>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	int N,five,six,seven,input;
	cin >> N;
	five=0;
	six=0;
	seven=0;
	for(int i=0;i<N;i++){
		cin >> input;
		if(input==5){
			five++;
		}
		else if(input==6){
			six++;
		}
		else{
			seven++;
		}
	}
	if(seven>=six&&seven>=five){
		cout << 7;
	}
	else if(six>=five){
		cout << 6;
	}
	else{
		cout << 5;
	}
}