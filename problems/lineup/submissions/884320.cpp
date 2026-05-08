#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
bool comp(vector<int> A,vector<int> B){
	return A[0]<B[0];
}
int main(){
	int N,input,pos,zeroes,start,end,answer;
	bool terminate = false;
	vector<vector<int>> cows;
	vector<int> breeds_ex,breeds;
	cin >> N;
	for(int i=0;i<N;i++){
		cows.push_back({});
		cin >> input;
		cows[i].push_back(input);
		cin >> input;
		cows[i].push_back(input);
		breeds_ex.push_back(input);
	}
	sort(cows.begin(),cows.end(),comp);
	sort(breeds_ex.begin(),breeds_ex.end());
	breeds.push_back(breeds_ex[0]);
	for(int i=1;i<breeds_ex.size();i++){
		if(breeds_ex[i]!=breeds_ex[i-1]){
			breeds.push_back(breeds_ex[i]);
		}
	}
	for(int i=0;i<N;i++){
		pos=-1;
		for(int j=32768;j>0;j/=2){
			if(pos+j<breeds.size()){
				if(breeds[pos+j]<=cows[i][1]){
					pos+=j;
				}
			}
		}
		cows[i][1]=pos;
	}
	for(int i=0;i<breeds.size();i++){
		breeds[i]=0;
	}
	start=0;
	end=-1;
	answer=2000000000;
	zeroes=breeds.size();
	while(true){
		while(true){
			if(zeroes==0){
				answer=min(answer,cows[end][0]-cows[start][0]);
				break;
			}
			end++;
			if(end>=N){
				terminate=true;
				break;
			}
			if(breeds[cows[end][1]]==0){
				zeroes--;
			}
			breeds[cows[end][1]]++;
		}
		if(terminate||start+1>=N){
			break;
		}
		if(breeds[cows[start][1]]==1){
			zeroes++;
		}
		breeds[cows[start][1]]--;
		start++;
	}
	cout << answer;
}