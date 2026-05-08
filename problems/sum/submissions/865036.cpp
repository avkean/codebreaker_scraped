#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int readInt() {
    int x = 0;
    char ch = getchar_unlocked();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9'){
		x = (x << 3) + (x << 1) + ch - '0';
		ch = getchar_unlocked();
	}
    return x;
}
signed main(){
	int N = readInt();int a=0,b=0;
	for(int i = 0; i < N; i++) {
		a+=readInt();b+=readInt();
	}
	cout<<a<<' '<<b;
	return 0;
}
