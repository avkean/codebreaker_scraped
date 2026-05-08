#include <bits/stdc++.h>
using namespace std;
int32_t main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n,m,q;
	cin >> n >> m >> q;
	int arr[n+5][m+5];
	memset(arr,0,sizeof(arr));
	for(int i=0; i<n; i++){
		for(int j=0; j<m; j++){
			char c;
			cin >> c;
			arr[i+1][j+1]=c-'0';
		}
	}
	int pref[n+5][m+5],catgirls[n+5][m+5],uwu[n+5][m+5],owo[n+5][m+5];
	memset(pref,0,sizeof(pref));
	memset(catgirls,0,sizeof(catgirls));
	memset(uwu,0,sizeof(uwu));
	memset(owo,0,sizeof(owo));
	for(int i=1; i<=n; i++){
		for(int j=1; j<=m; j++){
			pref[i][j]=arr[i][j]+pref[i-1][j]+pref[i][j-1]-pref[i-1][j-1];
			catgirls[i][j]=catgirls[i-1][j]+catgirls[i][j-1]-catgirls[i-1][j-1];
			uwu[i][j]=uwu[i][j-1];
			owo[i][j]=owo[i-1][j];
			if(arr[i][j]){
				if(arr[i+1][j]){
					catgirls[i][j]++;
					uwu[i][j]++;
				}
				if(arr[i][j+1]){
					catgirls[i][j]++;
					owo[i][j]++;
				}
			}
		}
	}
	for(int i=0; i<q; i++){
		int a,b,c,d;
		cin >> a >> b >> c >> d;
		int v=pref[c][d]-pref[a-1][d]-pref[c][b-1]+pref[a-1][b-1];
		int e=catgirls[c][d]-catgirls[a-1][d]-catgirls[c][b-1]+catgirls[a-1][b-1];
		e-=uwu[c][d]-uwu[c][b-1];
		e-=owo[c][d]-owo[a-1][d];
		cout << v-e << '\n';
	}
}
