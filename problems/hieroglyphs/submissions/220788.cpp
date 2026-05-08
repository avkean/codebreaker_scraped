#include <cstdio>
#include <cstring>
#include <queue>
#include <bitset>
#include <vector>
#include <algorithm>
using namespace std;
typedef pair<int,int> ii;
bitset <205> grid[205],vis[205];
vector <char> ans;
queue <ii> q[5];
char str[55],ref2[]={'W','A','K','J','S','D'};
int dx[]={0,0,1,-1};
int dy[]={1,-1,0,0};
int h,w;
int bfs(ii start, bool type){
	int cnt=0;
	q[type].push(start);
	vis[start.first][start.second]=1;
	while(!q[type].empty()){
		ii curr=q[type].front();
		q[type].pop();
		for(int x=0;x<4;x++){
			ii temp=ii(curr.first+dx[x],curr.second+dy[x]);
			if(temp.first<0||temp.first>=h||temp.second<0||temp.second>=w) continue;
			if(vis[temp.first][temp.second]) continue;
			if(!type){
				if(grid[temp.first][temp.second]) continue;
				vis[temp.first][temp.second]=1;
				q[type].push(temp);
			}
			else if(grid[temp.first][temp.second]){
				vis[temp.first][temp.second]=1;
				q[type].push(temp);
			}
			else{
				bfs(temp,0);
				cnt++;
			}
		}
	}
	return cnt;
}
int main(){
	scanf("%d %d",&h,&w);
	for(int x=0;x<h;x++){
		scanf("%s",str);
		vis[x].reset();
		for(int y=0;y<w;y++){
			bitset <4> bs(str[y]-(str[y]<='9'?48:87));
			for(int z=0;z<4;z++) grid[x][y*4+z]=bs[3-z];
		}
	}
	w*=4;
	for(int x=0;x<h;x++) if(!grid[x][0]&&!vis[x][0]) bfs(ii(x,0),0);
	for(int x=0;x<h;x++) if(!grid[x][w-1]&&!vis[x][w-1]) bfs(ii(x,w-1),0);
	for(int y=0;y<w;y++) if(!grid[0][y]&&!vis[0][y]) bfs(ii(0,y),0);
	for(int y=0;y<w;y++) if(!grid[h-1][y]&&!vis[h-1][y]) bfs(ii(h-1,y),0);
	for(int x=0;x<h;x++) for(int y=0;y<w;y++) if(grid[x][y]&&!vis[x][y]) ans.push_back(ref2[bfs(ii(x,y),1)]);
	sort(ans.begin(),ans.end());
	for(int x=0;x<ans.size();x++) printf("%c",ans[x]);
	return 0;
}