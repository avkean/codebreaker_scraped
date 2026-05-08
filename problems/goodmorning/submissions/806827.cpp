#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#ifdef LOCAL
#include <debug.hpp>
#else
#define dbg(...) false
#endif

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	const vector<int> d4i = {1, 0, -1, 0}, d4j = {0, 1, 0, -1};
	const vector<int> d8i = {1, 1, 1, 0, -1, -1, -1, 0};
	const vector<int> d8j = {1, 0, -1, 1, 1, 0, -1, -1};
	int r, c;
	cin >> r >> c;
	vector<string> g(r);
	for (int i = 0; i < r; i++){
		cin >> g[i];
	}
	auto bound = [&](int i, int j) -> bool{
		return (i >= 0 && j >= 0 && i < r && j < c);
	};
	vector<vector<int>> color(r, vector<int>(c, -1));
	vector<vector<char>> vis(r, vector<char>(c, false));
	int col = 0;
	for (int i = 0; i < r; i++){
		for (int j = 0; j < c; j++){
			if (!vis[i][j] && g[i][j] == '1'){
				vis[i][j] = true;
				color[i][j] = col;
				stack<int> ii, jj;
				ii.push(i);
				jj.push(j);
				while (ii.size()){
					int iii = ii.top();
					int jjj = jj.top();
					ii.pop();
					jj.pop();
					for (int d = 0; d < 4; d++){
						int ni = iii + d4i[d];
						int nj = jjj + d4j[d];
						if (bound(ni, nj) && !vis[ni][nj] && g[ni][nj] == '1'){
							vis[ni][nj] = true;
							color[ni][nj] = col;
							ii.push(ni);
							jj.push(nj);
						}
					}
				}
				col++;
			}
		}
	}
	vis.assign(r, vector<char>(c, false));
	int seen = -1;
	bool ok;
	auto dfs2 = [&](auto &&me, int i, int j) -> void{
	};
	if (col == 0){
		cout << "0 0 0\n";
		return 0;
	}
	vector<int> holes(col, 0);
	for (int i = 0; i < r; i++){
		for (int j = 0; j < c; j++){
			if (g[i][j] == '0' && !vis[i][j]){
				vis[i][j] = true;
				seen = -1;
				ok = true;
				stack<int> ii, jj;
				ii.push(i);
				jj.push(j);
				while (ii.size()){
					int iii = ii.top();
					int jjj = jj.top();
					ii.pop();
					jj.pop();
					for (int d = 0; d < 8; d++){
						int ni = iii + d8i[d];
						int nj = jjj + d8j[d];
						if (!bound(ni, nj)){
							ok = false;
							continue;
						}
						if (g[ni][nj] == '0'){
							if (!vis[ni][nj]){
								vis[ni][nj] = true;
								ii.push(ni);
								jj.push(nj);
							}
						}
						else{
							if (seen == -1){
								seen = color[ni][nj];
							}
							else{
								if (seen != color[ni][nj]){
									ok = false;
								}
							}
						}
					}
				}
				if (ok && seen != -1){
					holes[seen]++;
				}
			}
		}
	}
	int zer = 0, one = 0, two = 0;
	for (int i : holes){
		zer += (i == 0);
		one += (i == 1);
		two += (i == 2);
	}
	int zao = two;
	int shang = zer - one;
	int hao = one;
	assert(zao + shang + hao * 2 == col);
	cout << zao << ' ' << shang << ' ' << hao << '\n';
}
