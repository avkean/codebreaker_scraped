#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

string s; int q;
int n, pos[100005];
char stuf[100005];
int brr[1001][100001];

void solve(){
	getline(cin, s);
	cin >> q;
	n = (int)s.length();
	int cnt = 0;
	for(int i=0;i<n;i++){
		if(s[i] >= '0' && s[i] <= '9')pos[++cnt] = i, stuf[cnt] = s[i];
		else if(s[i] >= 'a' && s[i] <= 'z')pos[++cnt] = i, stuf[cnt] = s[i];
		else if(s[i] >= 'A' && s[i] <= 'Z'){
			pos[++cnt] = i;
			stuf[cnt] = s[i] + 32;
		}
	}
	pos[cnt+1] = n;
	pos[0] = -1;
	int loop = (cnt <= 1000 ? 1000 : 100);
	loop = min(loop, cnt);
	for(int i=1;i<=loop;i++){
		for(int j = i; j <= cnt; j++){
			if(i == 1)brr[i][j] = 1;
			else if(i == 2)brr[i][j] = (stuf[j] == stuf[j-1]);
			else brr[i][j] = (stuf[j] == stuf[j-i+1] && brr[i-2][j-1]);
		}
	}
	while(q--){
		int x; cin >> x;
		int mx = 0;
		for(int i = x; i <= cnt; i++){
			if(brr[x][i])mx = max(mx, pos[i] - pos[i - x + 1] + 1);
		}
		for(int i = x; i <= cnt; i++){
			if(brr[x][i] && mx == pos[i] - pos[i - x + 1] + 1){
				for(int j = pos[i-x+1]; j <= pos[i]; j++)cout << s[j];
				cout << '\n';
			}
		}
		cout << '\n';
	}
}

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int tc = 1;
	//cin >> tc;
	for(int tc1=1;tc1<=tc;tc1++){
		// cout << "Case #" << tc1 << ": ";
		solve();
	}
}
