#include <iostream>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	int N,M;
	cin >> N >> M;
	for(int i=0;i<N;i++){
		for(int j=0;j<M;j++){
			cout << "9";
		}
		cout << "\n";
	}
}