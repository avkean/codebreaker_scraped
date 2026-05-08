#include <iostream>
#include <vector>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int Q,X,type;
	vector<vector<int>> ducks;
	cin >> Q;
	for(int i=0;i<Q;i++){
		cin >> type;
		if(type==1){
			cin >> X;
			if(ducks.empty()){
				ducks.push_back({X,1});
			}
			else if(ducks[ducks.size()-1][0]!=X){
				ducks.push_back({X,1});
			}
			else{
				ducks[ducks.size()-1][1]++;
			}
		}
		else{
			if(ducks.empty()){
				cout << "0\n";
			}
			else{
				cout << ducks[ducks.size()-1][1] << "\n";
				ducks.pop_back();
			}
		}
	}
}