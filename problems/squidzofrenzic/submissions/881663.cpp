#include <iostream>
#include <vector>
using namespace std;
int main(){
	int N,M,B,answer,pos,current;
	cin >> N >> M;
	vector<int> iPads={0};
	for(int i=0;i<N;i++){
		cin >> B;
		iPads.push_back(iPads.back()+B);
	}
	answer=0;
	for(int i=536870912;i>0;i/=2){
		current=0;
		for(int j=0;j<M;j++){
			pos=0;
			for(int k=65536;k>0;k/=2){
				if(pos+k<=N){
					if(iPads[pos+k]<=current+answer+i){
						pos+=k;
					}
				}
			}
			current=iPads[pos];
		}
		if(pos<N){
			answer+=i;
		}
	}
	cout << answer+1;
}