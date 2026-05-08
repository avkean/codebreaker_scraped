#include <bits/stdc++.h>
using namespace std;
#define int long long
int h1,w1,h2,w2;

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);

    cin>>h1>>w1;
    vector<vector<int>> a(h1, vector<int>(w1));
    for(int i=0;i<h1;i++){
        for(int j=0;j<w1;j++){
            cin>>a[i][j];
        }
    }

    cin>>h2>>w2;
    vector<vector<int>> b(h2, vector<int>(w2));
    for(int i=0;i<h2;i++){
        for(int j=0;j<w2;j++){
            cin>>b[i][j];
        }
    }

    for(int i=0;i<(1<<h1);i++){
        for(int j=0;j<(1<<w1);j++){

            vector<int> row, col;

            for(int k=0;k<h1;k++){
                if((i & (1ll<<k))==0) row.push_back(k);
            }
            for(int k=0;k<w1;k++){
                if((j & (1ll<<k))==0) col.push_back(k);
            }


            if(row.size()!=h2 || col.size()!=w2) continue;

            bool match=1;
            for(int k=0;k<h2;k++){
                for(int l=0;l<w2;l++){
                    if(a[row[k]][col[l]] != b[k][l]){
                        match=0;
                        break;
                    }
                }
            }

            if(match){
                cout<<"Yes";
                return 0;
            }
        }
    }

    cout<<"No";
}