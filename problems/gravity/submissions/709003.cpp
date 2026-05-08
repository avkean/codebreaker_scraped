#include <bits/stdc++.h>
using namespace std;
const int MAXN=555;
deque <pair<pair<int,int>,int>> q;
int arr[MAXN][MAXN];
int dis[MAXN][MAXN][2];
int n,m,bx,by;
int drop(int x, int y, int g){
	if(g%2==1){
		for(int i=x;i>=0;i--){
			if(i==bx and y==by){
				return bx;
			}
			if(arr[i][y]==0){
				return i+1;
			}
		}
	}else{
		for(int i=x;i<n;i++){
			if(i==bx and y==by){
				return bx;
			}
			if(arr[i][y]==0){
				return i-1;
			}
		}
	}
	return -1;
}
int main(){
	memset(dis,-1,sizeof(dis));
	int x,y,newx,newy,sx,sy;
	int g;
	char a;
	cin>>n>>m;
	for(int i=0;i<n;i++){
		for(int j=0;j<m;j++){
			cin>>a;
			if(a=='#'){
				arr[i][j]=0;
			}else if(a=='.'){
				arr[i][j]=1;
			}else if(a=='C'){
				arr[i][j]=1;
				sx=i;
				sy=j;
			}else{
				bx=i;
				by=j;
				arr[i][j]=1;
			}
		}
	}
	x=drop(sx,sy,g);
	if (x==-1){
		cout<<-1;
		return 0;
	}
	q.push_back({{x,sy},0});
	dis[x][sy][0]=0;
	int ys[2]={-1,+1};
	int ans=-1;
	while(!q.empty()){
		x=q.front().first.first;
		y=q.front().first.second;
		g=q.front().second;
		q.pop_front();
		//cout<<x<<' '<<y<<' '<<g<<' '<<dis[x][y]<<'\n';
		if(x==bx and y==by){
			if(ans==-1) ans=dis[x][y][g%2];
			ans=min(ans,dis[x][y][g%2]);
		}
		for(int i=0;i<2;i++){
			newy=y+ys[i];
			newx=drop(x,newy,g);
			if(newx==-1) continue;
			if(newy>=m or newy<0) continue;
			if(arr[x][newy]!=1) continue;
			if(dis[newx][newy][g%2]!=-1 and dis[newx][newy][g%2]<=dis[x][y][g%2]) continue;
			q.push_front({{newx,newy},g%2});
			dis[newx][newy][g%2]=dis[x][y][g%2];
		}
		newx=drop(x,y,g+1);
		if(newx!=-1 and(dis[newx][y][(g+1)%2]==-1 or dis[newx][y][(g+1)%2]>dis[x][y][g%2]+1)){
			q.push_back({{newx,y},(g+1)%2});
			dis[newx][y][(g+1)%2]=dis[x][y][g%2]+1;
		}
	}
	cout<<ans;
}

