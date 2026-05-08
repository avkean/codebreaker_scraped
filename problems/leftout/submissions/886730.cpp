#include <iostream>
#include <vector>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	int N,Q,A;
	vector<int> students;
	cin >> N >> Q;
	for(int i=0;i<N;i++){
		students.push_back(0);
	}
	for(int i=0;i<Q;i++){
		cin >> A;
		students[A-1]=1;
	}
	for(int i=0;i<N;i++){
		if(students[i]==0){
			cout << i+1 << " ";
		}
	}
}