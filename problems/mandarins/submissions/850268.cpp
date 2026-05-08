#include <iostream>
#include <vector>
using namespace std;
int main(){
	long long N,K,pow2,answer;
	vector<long long> V,pow2s;
	cin >> N >> K;
	K+=1;
	K%=1000000007;
	V.push_back(K);
	pow2=1;
	pow2s={1};
	while(pow2<500000000000000000){
		pow2*=2;
		V.push_back((V.back()*V.back())%1000000007);
		pow2s.push_back(pow2);
	}
	answer=1;
	for(int i=V.size()-1;i>=0;i--){
		if(N>=pow2s[i]){
			N-=pow2s[i];
			answer*=V[i];
			answer%=1000000007;
		}
	}
	cout << answer;
}