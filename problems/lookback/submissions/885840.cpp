#include <iostream>
#include <vector>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	vector<long long> C={0};
	long long Q,O,val;
	cin >> Q;
	for(int i=0;i<Q;i++){
		cin >> O >> val;
		if(O==1){
			C.push_back(val);
		}
		else{
			if(val>C.size()){
				cout << 0 << "\n";
			}
			else{
				cout << C[C.size()-val] << "\n";
			}
			C.push_back(C.back());
		}
	}
	cout << C.back();
}