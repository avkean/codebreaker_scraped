#include <bits/stdc++.h>
using namespace std;
#define int long long 

int arr[301][301];
bool checked[301][301][133];


int x,y;
int endx,endy;
int dx[] = {0, 0, -1, 1};
int dy[] = {1, -1, 0, 0};
int maxdist=1e18;

struct State{
	int x,y,dur,dist;
};

void bfs(int a, int b, int c, int d){
	queue<State> mov;
	mov.push({a,b,c,d});
	while (!mov.empty()){
	State cur=mov.front();
	mov.pop();
	if (checked[cur.x][cur.y][cur.dur]==true) continue;
	checked[cur.x][cur.y][cur.dur]=true;
	for (int i=0; i<4; i++){
		int nx= cur.x +dx[i];
		int ny = cur.y +dy[i];
		if(nx<0 || ny<0 || nx>=x || ny>=y) continue;
		if (arr[nx][ny]==1e18) continue;
		if (nx==endx && ny==endy){
			cout<<cur.dist+1<<endl;
			return;
		}
		if (arr[nx][ny]==1){
			if (cur.dur==0) continue;
			if (checked[nx][ny][cur.dur]) continue;
			mov.push({nx,ny,cur.dur-1,cur.dist+1});
		}
		if (arr[nx][ny]==0){
			mov.push({nx,ny,cur.dur,cur.dist+1});
		}
	}
	}
	cout<<-1<<endl;
	return;
	

}

int32_t main(){
cin>>x>>y;
int durability;
cin>>durability;
int sx,sy;
for(int i=0; i<x; i++){
string s;
cin>>s;
int counter=0;
for(char c:s){
	if (c=='S'){
		sx=i;
		sy=counter;
		
	}else if (c=='B'){
		arr[i][counter]=1e18;
	
	}else if (c=='W'){
		arr[i][counter]=1;
	
	}else if (c=='E'){
		endx=i;
		endy=counter;
	}else if (c=='.'){
		arr[i][counter]=0;
	}
	counter++;

}
}

bfs(sx,sy,durability,0);


}
