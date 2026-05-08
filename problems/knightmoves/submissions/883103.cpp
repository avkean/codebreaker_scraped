#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	int N;
	cin >> N;
	int Kx, Ky;
	cin >> Kx >> Ky;
	Kx--; Ky--;
	int Px, Py;
	cin >> Px >> Py;
	Px--; Py--;
	int T;
	cin >> T;
	int V[N][N];
	memset(V, -1, sizeof(V));
	V[Kx][Ky] = 0;
	for(int i = 0; i < T; i++){
		int Tx, Ty;
		cin >> Tx >> Ty;
		Tx--; Ty--;
		V[Tx][Ty] = 1e9;
	}
	pair<int,int>D[8] = {{2,1},{2,-1},{-2,1},{-2,-1},{1,2},{-1,2},{1,-2},{-1,-2}};
	queue<pair<int,int>>q;
	q.push({Kx,Ky});
	while(!q.empty()){
		pair<int,int> t = q.front();
		q.pop();
		for(pair<int,int> d : D){
			if (t.first+d.first<N&&t.first+d.first>=0&&t.second+d.second<N&&t.second+d.second>=0&&V[t.first+d.first][t.second+d.second]==-1){
				q.push({t.first+d.first,t.second+d.second});
				V[t.first+d.first][t.second+d.second] = V[t.first][t.second]+1;
			}
		}
	}
	cout << V[Px][Py];
	
}