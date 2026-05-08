#include <iostream>
#include <vector>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	long long Q,X,type,current;
	vector<long long> line;
	current=0;
	cin >> Q;
	for(int i=0;i<Q;i++){
		cin >> type;
		if(type==1){
			cin >> X;
			line.push_back(X);
		}
		else if(type==2){
			line.pop_back();
		}
		else{
			cout << line[current] << "\n";
			current++;
		}
	}
}