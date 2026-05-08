#include<bits/stdc++.h>
using namespace std;
#define ll long long

int main(){
	ll n;
	cin >> n;
	for(int i = 1; i <= n; i++){
		string x;
		cin >> x;
		if(x == "bribritt" || x == "childsetter"){
			cout << 1;
		}
		else if(x == "桜沢"){
			string y;
			cin  >> y;
			if(y == "墨"){
				cout << 0;
			}
		}
		else{ cout << 0;}
	}
}
