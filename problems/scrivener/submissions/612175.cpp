#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pii pair<ll,ll>
#define f first
#define s second
#define pb emplace_back
#pragma GCC optimize("Ofast")

const ll mxn = 1e6 + 5;

ll depth[mxn];
ll twok[mxn][20];
char mp[mxn];

int kpar(int x, int k) {
	for (ll j = 0; j < 20; j++) {
		if (x == -1) break;
		if (k & (1 << j)) x = twok[x][j];
	}
	return x;
}

ll cnt = 1; //0 is the root node

void Init() {
    for (ll i = 0; i < 1; i++) {
		for (ll j = 0; j < 20; j++) {
			twok[i][j] = 0;
		}
	}
}

void TypeLetter(char L) {
	//add letter L to the tree
    mp[cnt] = L;
    twok[cnt][0] = cnt - 1;
    depth[cnt] = depth[cnt - 1] + 1;
    
    for (ll i = 1; i < 20; i++) twok[cnt][i] = twok[twok[cnt][i-1]][i-1];

    cnt++;
}

void UndoCommands(int U) {
    ll src = cnt - U - 1;
    
    for (ll i = 0; i < 20; i++) twok[cnt][i] = twok[src][i];
    mp[cnt] = mp[src];
    depth[cnt] = depth[src];

    cnt++;
}

char GetLetter(int P) {
    int cur = cnt - 1;
    int t = depth[cur] - P - 1;

    return mp[kpar(cur, t)];
}