#include <iostream>
#include <vector>
using namespace std;
int main(){
	int N,M,a;
	vector<int> answer;
	cin >> N >> M;
	for(int i=0;i<=N;i++){
		answer.push_back(-1);
	}
	for(int i=0;i<M;i++){
		cin >> a;
		answer[a]=0;
	}
	answer[0]=1;
	if(answer[1]==-1){
		answer[1]=1;
	}
	for(int i=2;i<=N;i++){
		if(answer[i]==-1){
			answer[i]=(answer[i-1]+answer[i-2])%1000000007;
		}
	}
	cout << answer[N];
}