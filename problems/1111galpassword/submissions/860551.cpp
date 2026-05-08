#include <iostream>
#include <vector>
using namespace std;
int main(){
	long long N,newvalue,answer;
	cin >> N;
	vector<long long> goodpotatoes,goodpotatoes2;
	goodpotatoes={1,1,1,1,1,1,1,1,1};
	goodpotatoes2={1,1,1,1,1,1,1,1,1};
	while(N!=1){
		for(int i=0;i<9;i++){
			newvalue=0;
			for(int j=-1;j<=1;j++){
				if(i+j>=0 && i+j<9){
					newvalue+=goodpotatoes2[i+j];
				}
			}
			goodpotatoes[i]=newvalue%998244353;
		}
		for(int i=0;i<9;i++){
			goodpotatoes2[i]=goodpotatoes[i];
		}
		N--;
	}
	answer=0;
	for(int i=0;i<9;i++){
		answer+=goodpotatoes[i];
	}
	answer%=998244353;
	cout << answer;
}