#include <iostream>
#include <vector>
using namespace std;
int main(){
	int n,m,w,v;
	vector<vector<int>> coins={{}};
	cin >> n >> m;
	for(int i=0;i<=m;i++){
		coins[0].push_back(0);
	}
	for(int i=1;i<=n;i++){
		cin >> w >> v;
		coins.push_back({});
		for(int j=0;j<=m;j++){
			coins[i].push_back(coins[i-1][j]);
			if(j>=w){
				if(coins[i-1][j-w]+v>coins[i][j]){
					coins[i][j]=coins[i-1][j-w]+v;
				}
			}
		}
	}
	cout << coins[n][m];
}