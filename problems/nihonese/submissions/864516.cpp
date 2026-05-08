#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define endl '\n'

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n,m,b=0,count=0; cin >> n >> m;
    string s,t; cin >> s >> t;
    for (int i=0; i<n-1; i++){
		if (s[i] != 'a' and s[i] != 'e' and s[i] != 'i' and s[i] != 'o' and s[i] != 'u' and s[i] != 'n'){
			if (s[i+1] != 'a' and s[i+1] != 'e' and s[i+1] != 'i' and s[i+1] != 'o' and s[i+1] != 'u'){
				b = 1;
				break;
			}
		}
	}
	if (s[n-1] != 'a' and s[n-1] != 'e' and s[n-1] != 'i' and s[n-1] != 'o' and s[n-1] != 'u' and s[n-1] != 'n') b=1;
	if (b == 0) count++;
	b=0;
	for (int i=0; i<m-1; i++){
		if (t[i] != 'a' and t[i] != 'e' and t[i] != 'i' and t[i] != 'o' and t[i] != 'u' and t[i] != 'n'){
			if (t[i+1] != 'a' and t[i+1] != 'e' and t[i+1] != 'i' and t[i+1] != 'o' and t[i+1] != 'u'){
				b = 1;
				break;
			}
		}
	}
	if (t[m-1] != 'a' and t[m-1] != 'e' and t[m-1] != 'i' and t[m-1] != 'o' and t[m-1] != 'u' and t[m-1] != 'n') b=1;
	if (b == 0) count++;
	if (count == 0) cout << "zero";
	else if (count == 1) cout << "wan";
	else cout << "su";
}