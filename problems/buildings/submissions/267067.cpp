#include <bits/stdc++.h>
using namespace std;

#define int long long 
typedef pair<int,int> pii;

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int r,c,a,b;
	cin >> r >> c >> a >> b;
	
	int arr[r+5][c+5];
	
	for(int x=1;x<=r;x++){
		for(int y=1;y<=c;y++){
			cin >> arr[x][y];
		}
	}
	
	vector<int>horizontal[r+5];
	for(int x=1;x<=r;x++){
		//initial length
		deque<pii>d;
		for(int y=1;y<=b;y++){
			while(!d.empty()&&d.back().first<=arr[x][y]){
				d.pop_back();
			}
			d.push_back({arr[x][y],y});
		}
		horizontal[x].push_back(d.front().first);
		
		for(int y=b+1;y<=c;y++){
			while(!d.empty()&&d.front().second<=y-b){
				d.pop_front();
			}
			while(!d.empty()&&d.back().first<=arr[x][y]){
				d.pop_back();
			}
			d.push_back({arr[x][y],y});
			horizontal[x].push_back(d.front().first);
		}
		
	}
	
	//vertical
	int best=LONG_LONG_MAX;
	for(int x=0;x<horizontal[1].size();x++){
		deque<pii>d;
		//initial length
		for(int y=1;y<=a;y++){
			while(!d.empty()&&d.back().first<=horizontal[y][x]){
				d.pop_back();
			}
			d.push_back({horizontal[y][x],y});
		}
		best=min(best,d.front().first);
		
		for(int y=a+1;y<=r;y++){
			while(!d.empty()&&d.front().second<=y-a){
				d.pop_front();
			}
			while(!d.empty()&&d.back().first<=horizontal[y][x]){
				d.pop_back();
			}
			d.push_back({horizontal[y][x],y});
			best=min(best,d.front().first);
		}
	}
	
	cout << best;
}
