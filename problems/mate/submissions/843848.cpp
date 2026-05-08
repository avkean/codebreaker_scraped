#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int R, C; cin >> R >> C;
	vector<string> board (R, string(C, '.')); //LET IT BE ZERO INDEXEDDD

	vector<vector<int>> start;
	
	for (int i=0; i<R; i++){
		cin >> board[i];
		for (int j=0; j<C; j++){
			if (board[i][j] == 'M') start.push_back({i, j});
			}
		}
	
	queue<tuple<int, int, int, int>> q; //row, col, dist, and current latter;
	for (auto& startCords : start){
		q.push({startCords[0], startCords[1], 0, 1});
		}
	
	vector<int> vert {0, 0, 1, -1};
	vector<int> hori {1, -1, 0, 0};
	vector<vector<vector<bool>>> visited (R, (vector<vector<bool>>(C, vector<bool> (5, false))));
	while (!q.empty()){
		auto [r, c, dist, mate] = q.front(); q.pop();
		if (visited[r][c][mate]) continue;
		if (mate == 4) {
			cout << dist;
			return 0;
			}
		
		visited[r][c][mate] = true;
		
		for (int i=0; i<4; i++){
			int nr = r + vert[i];
			int nc = c + hori[i];
			
			int nextMate = mate;
			
			if (nr>=0 && nr < R && nc>=0 && nc<C){
				if (mate == 1 && board[nr][nc] == 'A') nextMate++;
				else if (mate == 2 && board[nr][nc] == 'T') nextMate++;
				else if (mate == 3 && board[nr][nc] == 'E') nextMate++;
				q.push({nr, nc, dist+1, nextMate});
				
				}
			}
		}
		cout << "-1";
}

