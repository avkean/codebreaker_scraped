//I HOPE I GET ALL A1S FOR SECONDARY SCHOOL!!!
//JESUS IS LORD
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main (){
	int n; cin >> n;
	string s; cin >> s;
	int t = 0, c = 0, m = 0;
	for (int i = 0; i < n; ++i){
		if (s[i] == 'o'){
			++t;
			++c;
			m =  max(m,c);
		} else{
			c = 0;
		}
	}
	int sum = (t * 10) + (m * 5);
	cout << sum << "\n";

		
	return 0;
}
				

