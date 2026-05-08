#include <iostream>
#include <vector>
using namespace std;
int main(){
	int Q,X,size,type,pos;
	vector<int> V;
	cin >> Q;
	size=0;
	for(int i=0;i<1048576;i++){
		V.push_back(0);
	}
	for(int i=0;i<Q;i++){
		cin >> type;
		if(type==1){
			pos=1;
			while(pos<524288){
				if(V[pos]==V[2*pos]){
					pos*=2;
				}
				else{
					pos=pos*2+1;
				}
			}
			V[pos]=0;
			pos/=2;
			while(pos>0){
				V[pos]=V[2*pos+1];
				if(V[2*pos]>V[2*pos+1]){
					V[pos]=V[2*pos];
				}
				pos/=2;
			}
			size--;
		}
		else if(type==2){
			cin >> X;
			V[524288+i]=X;
			pos=(524288+i)/2;
			while(pos>0){
				V[pos]=V[2*pos+1];
				if(V[2*pos]>V[2*pos+1]){
					V[pos]=V[2*pos];
				}
				pos/=2;
			}
			size++;
		}
		else if(type==3){
			cout << size << "\n";
		}
		else{
			cout << V[1] << "\n";
		}
	}
}