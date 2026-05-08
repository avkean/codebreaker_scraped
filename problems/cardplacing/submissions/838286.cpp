#include<bits/stdc++.h>
using namespace std;

int main(){
	bool agotone = false;
	bool agotn = false;
	int n = 0;
	int uselessone = 0;
	int uselesstwo = 0;
	cin >> n >> uselessone >> uselesstwo;
	for(int i = 0;i<uselessone;i++){
		int temp = 0;
		cin >> temp;
		if(temp == n){
			agotn = true;
		}
		if(temp == 1){
			agotone = true;
		}
	}
	if(agotone && agotn){
		cout << "Bob";
	}
	else{
		cout << "Alice";
	}
}
