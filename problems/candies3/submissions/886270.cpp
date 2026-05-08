#include <iostream>
using namespace std;
int main(){
	long long t,n,c,w,answer,wrappers;
	cin >> t;
	for(int i=0;i<t;i++){
		cin >> n >> c >> w;
		answer=n/c;
		wrappers=n/c;
		while(wrappers>=w){
			answer+=wrappers/w;
			wrappers=(wrappers%w)+(wrappers/w);
		}
		cout << answer << "\n";
	}
}