#include <iostream>
using namespace std;
int main(){
	int a,b,n;
	cin >> n;
	while(n>0){
		cin >> a >> b;
		int og_a = a;
		for(int i = 0;i < b-1;i++){
			a*=og_a;
		}
		cout << a << "\n";
		n--;
	}
}