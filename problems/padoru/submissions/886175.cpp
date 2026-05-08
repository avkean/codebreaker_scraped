#include <bits/stdc++.h>
using namespace std;
#define int long long

bool good[1005][1005];
int changes[1005][1005];

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	memset(changes,-1,sizeof(changes));
	int r,c; scanf("%lld%lld",&r,&c);
	for (int i = 1; i <= r; i++) {
		for (int j = 1; j <= c; j++) {
			scanf(" %lld",&good[j][i]);
		}
	}
	deque<pair<int,int>> q; q.push_back({1,1}); changes[1][1] = 0;
	while (!q.empty()) {
		int x = q.front().first; int y = q.front().second;
		int ch = changes[x][y]; q.pop_front();
		if (good[x][y]) {
			if (y != r) {
				if (changes[x][y+1] > ch+1 || changes[x][y+1] == -1) {
					changes[x][y+1] = ch+1;
					q.push_back({x,y+1});
				}
			}
			if (y != 1) {
				if (changes[x][y-1] > ch+1 || changes[x][y-1] == -1) {
					changes[x][y-1] = ch+1;
					q.push_back({x,y-1});
				}
			}
			if (x != c) {
				if (changes[x+1][y] > ch || changes[x+1][y] == -1) {
					changes[x+1][y] = ch;
					q.push_front({x+1,y});
				}
			}
			if (x != 1) {
				if (changes[x-1][y] > ch|| changes[x-1][y] == -1) {
					changes[x-1][y] = ch;
					q.push_front({x-1,y});
				}
			}
		} else {
			if (y != r) {
				if (changes[x][y+1] > ch || changes[x][y+1] == -1) {
					changes[x][y+1] = ch;
					q.push_front({x,y+1});
				}
			}
			if (y != 1) {
				if (changes[x][y-1] > ch || changes[x][y-1] == -1) {
					changes[x][y-1] = ch;
					q.push_front({x,y-1});
				}
			}
			if (x != c) {
				if (changes[x+1][y] > ch+1 || changes[x+1][y] == -1) {
					changes[x+1][y] = ch+1;
					q.push_back({x+1,y});
				}
			}
			if (x != 1) {
				if (changes[x-1][y] > ch+1 || changes[x-1][y] == -1) {
					changes[x-1][y] = ch+1;
					q.push_back({x-1,y});
				}
			}
		}
	}
	printf("%lld",changes[c][r]);
} 