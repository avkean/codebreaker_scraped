#include <iostream>
#include <vector>
using namespace std;
int main(){
	long long N,T,log2,pow2,input,pos,answer;
	vector<long long> S;
	answer=0;
	cin >> N >> T;
	for(int i=0;i<=30;i++){
		S.push_back(0);
	}
	for(int i=0;i<N;i++){
		cin >> input;
		log2=0;
		while(input>1){
			input/=2;
			log2++;
		}
		S[log2]++;
	}
	pos=30;
	while(true){
		if(S[pos]==0){
			pos--;
		}
		else{
			break;
		}
	}
	while(true){
		pow2=1;
		for(int i=0;i<pos;i++){
			pow2*=2;
		}
		if(pos==-1||T==0){
			break;
		}
		if(S[pos]<=T){
			answer+=S[pos]*pow2;
			if(pos==0){
				break;
			}
			S[pos-1]+=2*S[pos];
			T-=S[pos];
			pos--;
		}
		else{
			answer+=T*pow2;
			T=0;
		}
	}
	cout << answer;
}