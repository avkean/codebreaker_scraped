#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
	int N,K,input;
	vector<int> A;
	cin >> N >> K;
	for(int i=0;i<N;i++){
		cin >> input;
		A.push_back(input);
	}
	sort(A.begin(),A.end());
	cout << A[K-1];
}