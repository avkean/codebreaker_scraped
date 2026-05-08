#include <iostream>
#include <vector>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	int N,Q,T,L,R,input;
	vector<int> A={0};
	cin >> N;
	for(int i=0;i<N;i++){
		cin >> input;
		A.push_back(A[i]+input);
	}
	cin >> Q;
	for(int i=0;i<Q;i++){
		cin >> L >> R;
		cout << A[R]-A[L-1] << "\n";
	}
	cin >> T;
	for(int i=0;i<T;i++){
		cin >> L >> R;
		cout << A[R+1]-A[L] << "\n";
	}
}