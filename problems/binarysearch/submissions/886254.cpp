#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
	int N,Q,input,pos;
	vector<int> A;
	cin >> N >> Q;
	for(int i=0;i<N;i++){
		cin >> input;
		A.push_back(input);
	}
	sort(A.begin(),A.end());
	for(int i=0;i<Q;i++){
		cin >> input;
		pos=-1;
		for(int j=65536;j>0;j/=2){
			if(pos+j<N){
				if(A[pos+j]<input){
					pos+=j;
				}
			}
		}
		cout << pos+1 << "\n";
	}
}