#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
bool comp(vector<long long> A,vector<long long> B){
	return A[1]<B[1];
}
int main(){
	long long N,K,input,answer,pos;
	vector<vector<long long>> tyx;
	cin >> N >> K;
	for(int i=0;i<N;i++){
		cin >> input;
		if(input==-1){
			tyx.push_back({K+1,0});
		}
		else{
			tyx.push_back({input,0});
		}
	}
	for(int i=0;i<N;i++){
		cin >> input;
		tyx[i][1]=input;
	}
	sort(tyx.begin(),tyx.end(),comp);
	answer=0;
	pos=0;
	while(K>0){
		if(tyx[pos][0]>K){
			answer+=K*tyx[pos][1];
			K=0;
		}
		else{
			answer+=tyx[pos][0]*tyx[pos][1];
			K-=tyx[pos][0];
		}
		pos++;
	}
	cout << answer;
}