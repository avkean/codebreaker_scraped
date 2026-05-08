#include <bits/stdc++.h>
using namespace std;
#define ll long long

inline long long readint() {
	long long x = 0;
	char ch = getchar_unlocked();
	while (ch < '0' || ch > '9')
		ch = getchar_unlocked();
	while (ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getchar_unlocked();
	}
	return x;
}

inline void print(int x){
	if(x > 9)print(x / 10);
	putchar(x % 10 + '0');
}

main(){
	ios_base::sync_with_stdio(0); cin.tie(0);
	int q = readint();
	ll query;
	for (int x = 0; x < q; x++){
		query = readint();
		
		ll ans;
		
		ans = 64 - __builtin_clzll(query+1);
		
		
		print(ans);
		putchar(' ');
	}
}
