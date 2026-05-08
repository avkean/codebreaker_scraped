#include <bits/stdc++.h>
using namespace std;
using ll =long long;
int main() {
	string s;
	cin >> s;
	if(s[0]!=s[1]) {
		if(s[2]==s[0]) {
			cout << 2;
		}
		else {
			cout << 1;
		}
	}
	else {
		for(ll i=2;i<s.size();i++) {
			if(s[i]!=s[0]) {
				cout << i+1;
				break;
			}
		}
	}
}