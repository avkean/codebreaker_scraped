#include <iostream>
#include <vector>
using namespace std;
int main(){
	int n,v,input;
	vector<int> coins;
	vector<vector<int>> combinations;
	cin >> n >> v;
	for(int i=0;i<n;i++){
		cin >> input;
		coins.push_back(input);
	}
	combinations.push_back({1});
	for(int i=1;i<=v;i++){
		combinations[0].push_back(0);
	}
	for(int i=1;i<=n;i++){
		combinations.push_back({});
		for(int j=0;j<=v;j++){
			combinations[i].push_back(0);
			for(int k=j;k>=0;k-=coins[i-1]){
				combinations[i][j]+=combinations[i-1][k];
				combinations[i][j]%=13371337;
			}
		}
	}
	cout << combinations[n][v];
}