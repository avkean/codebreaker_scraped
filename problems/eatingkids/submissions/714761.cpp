#include <bits/stdc++.h>
using namespace std;

signed main (void) {
	int N;
	cin >> N;
	vector <string> names;
	string name;
	string filler;
	string lol =  "bribritt";
	string lolol = "childsetter";
	string lololol = "桜沢";
	for (int i = 0; i < N; i++){
		cin >> name;
		if (name == lololol){
			cout << "0";
			cin >> filler;
		}
		else if (name == lol or name == lolol){
			cout << "1";
		} else {
			cout << "0";
		}
		
	}
}