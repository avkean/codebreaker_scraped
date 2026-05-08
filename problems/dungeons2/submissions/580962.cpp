#include <bits/stdc++.h>
#define int long long
#define debug(x) if(0) cout << #x << " is " << x << endl; 
using namespace std;
int N;
const int maxN = 100'005;
int S[maxN], P[maxN];
bool check(int X){
	debug(X);
	int prev[N + 5];
	int next[N + 5];
	int prevP[N + 5];
	int nextP[N + 5];
	for(int i=1;i<=N;i++){
		prev[i] = i - 1;
		next[i] = i + 1;
	}
	next[N] = 1;
	prev[1] = N;
	for(int i=1;i<=N;i++){
		nextP[i] = P[i];
		prevP[i] = P[i];
	}
	int vis[N + 5];
	memset(vis, 0, sizeof(vis));
	for(int i=1;i<=N;i++){
		int cur = X;
		int tot = 0;
		debug(i);
		if(vis[i]) continue;
		if(cur >= S[i]){
			tot |= P[i];
			cur |= P[i];
			vis[i] = true;
		}
		else continue;
		int l = prev[i];
		int r = next[i];
		while(true){
			debug(l)
			debug(r);
			if(r == i || l == i) return true;
			if(l != 0){
				if(cur >= S[l]){
					vis[l] = true;
					tot |= prevP[l];
					cur |= prevP[l];
					l = prev[l];
					continue;
				}
			}
			if(r != N + 1){
				if(cur >= S[r]){
					vis[r] = true;
					tot |= nextP[r];
					cur |= nextP[r];
					r = next[r];
					continue;
				}
			}
			break;
		}
		prev[r] = l;
		prevP[r] |= tot;
		next[l] = r;
		nextP[l] |= tot;
	}
	return false;
}
main(){
	cin >> N;
	for(int i=1;i<=N;i++) cin >> S[i];
	for(int i=1;i<=N;i++) cin >> P[i];
	int cur = 0;
	for(int i=32;i>=0;i--){
		int x = (1LL << i);
		int rest = x - 1;
		if(!check(cur + rest)) cur += x;
	}
	cout << cur;
}
