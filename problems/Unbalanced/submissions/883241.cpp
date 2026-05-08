#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n;
string s;
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int l = -1, r =-1;
	cin >> s;
	n = s.length();
	s = ' ' + s + '@';
	for (int i = 1; i < n; i++){
		if (s[i] == s[i+1]){
			l = i;
			r = i+1;
			break;
		}
		if (s[i] == s[i+2]){
			l = i;
			r = i+2;
		}
	}
	cout << l << " " << r;
}
