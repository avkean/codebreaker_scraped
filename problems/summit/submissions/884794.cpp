#include <iostream>
using namespace std;
int main(){
	long long m,d,k,d2,k2,height,current,twopow50;
	cin >> m >> d;
	k=-1;
	twopow50=1;
	for(int i=0;i<50;i++){
		twopow50*=2;
	}
	for(long long i=twopow50;i>0;i/=2){
		height=0;
		k2=k+i;
		d2=d;
		current=k2;
		while(true){
			height+=current;
			current/=d2;
			d2++;
			if(current==0){
				break;
			}
		}
		if(height<m){
			k+=i;
		}
	}
	cout << k+1;
}