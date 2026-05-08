#include <iostream>
#include <vector>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	long long Q,X,Y,pos;
	cin >> Q;
	vector<long long> tube;
	for(int i=0;i<200000;i++){
		tube.push_back(0);
	}
	pos=200000;
	for(int i=0;i<Q;i++){
		cin >> X;
		if(X==1){
			cin >> Y;
			tube.push_back(Y);
		}
		else if(X==2){
			cin >> Y;
			tube[pos-1]=Y;
			pos--;
		}
		else if(X==3){
			tube.pop_back();
		}
		else{
			pos++;
		}
	}
	for(int i=pos;i<tube.size();i++){
		cout << tube[i] << " ";
	}
}