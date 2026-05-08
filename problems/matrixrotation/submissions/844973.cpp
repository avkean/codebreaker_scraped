#include<bits/stdc++.h>
using namespace std;
#define int long long
#define REP(i, a, b) for (int i = a; i < b; i++)

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    
    int n,m,x; cin>>n>>m>>x;
    vector<vector<char>> matrix(n,vector<char>(m));
    REP(i,0,n) {
		REP(j,0,m) cin>>matrix[i][j];
	}
	if (x == 2) {
		REP(i,0,n) {
			REP(j,0,m) {
				cout<<matrix[n-1-i][m-1-j];
				
			}
			cout<<"\n";
		}
		return 0;
	}
	
	vector<vector<char>> ans(m,vector<char>(n));
	
	if (x==1) {
		REP(i,0,n) {
			REP(j,0,m) {
				ans[j][n-1-i] = matrix[i][j];			
			}	
		}	
	}
	
	if (x==3) {
		REP(i,0,n) {
			REP(j,0,m) {
				ans[m-1-j][i] = matrix[i][j];			
			}	
		}			
	}
	
	REP(i,0,m) {
		REP(j,0,n) {
			cout<<ans[i][j];
			
		}
		cout<<"\n";
	}
}
