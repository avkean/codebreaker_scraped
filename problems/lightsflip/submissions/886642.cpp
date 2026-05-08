#include <bits/stdc++.h>
using namespace std;
vector<vector<int>> board(2005, vector<int>(2005,0));
vector<vector<int>> pref(2005, vector<int>(2005,0));
int main() {
	// your code goes here
    int n,m,q;
    cin>>n>>m>>q;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    
    while(q--)
    {
        int a,b,c,d;
        cin>>a>>b>>c>>d;
        a++;
        b++;
        c++;
        d++;
        board[a][b] += 1;
        board[c+1][d+1] += 1;
        board[a][d+1] -= 1;
        board[c+1][b] -= 1;
    }
    
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            pref[i][j] = pref[i-1][j] + pref[i][j-1] - pref[i-1][j-1] + board[i][j];
			cout<<(pref[i][j] % 2 == 1)<<" ";
        }
		cout<<endl;
    }
}
