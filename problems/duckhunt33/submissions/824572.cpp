#include<bits/stdc++.h>
#include<cassert>
using namespace std;
#define int long long
#define REP(i, a, b) for (int i = a; i < (int)b; i++)

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int h1, w1; cin>>h1>>w1;
    int grid1[11][11];
    int grid2[11][11];
    REP(i,1,h1+1) {
		REP(j,1,w1+1) cin>>grid1[i][j];
	}
	int h2, w2; cin>>h2>>w2;
	REP(i,1,h2+1) {
		REP(j,1,w2+1) cin>>grid2[i][j];
	}
	int curheight = 1;
	REP(i,1,h1+1) {
		int curwidth = 1;
		REP(j,1,w1+1) {
			if (grid1[i][j] == grid2[curheight][curwidth]) curwidth++;
		}
		if (curwidth==w2+1) curheight++;
	} 
	if (curheight == h2+1) {
		cout<<"Yes\n";
	} else {
		cout<<"No\n";
	}
    
    
}

/*
4 5
1 2 3 4 5
6 7 8 9 10
11 12 13 14 15
16 17 18 19 20
2 3
6 8 9
16 18 19
*/

