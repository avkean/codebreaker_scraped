#include <bits/stdc++.h>

using namespace std;

int main(){
	long long n, m;
	cin >> n >> m;
	string s;
	long long count = 0;
	for (int i=0; i<m; i++){cin >> s;
		if (s=="LAND"){
			count ++;
			if (count > n) {
				cout << "PLAN REJECTED\n";
				return 0;
			 }
		}
		else if (s=="LEAVE"){count--;}
		else {count=0;}
	}
	cout << "PLAN ACCEPTED\n";
	
}