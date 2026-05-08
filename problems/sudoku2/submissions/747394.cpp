#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    vector<vector<int>> x;
    for (int i=0;i<9;i++) {
        vector<int> y;
        for (int j=0;j<9;j++) {
            int v;
            cin>>v;
            y.push_back(v);
        }
        x.push_back(y);
    }
    for (int i=0;i<9;i++) {
        vector<bool> y(9);
        for (int j=0;j<9;j++) {
            if (y[x[i][j]-1]==1) {
                cout<<"No";
                return 0;
            }
            else {
                y[x[i][j]-1]=1;
            }
        }
    }
    for (int i=0;i<9;i++) {
        vector<bool> y(9);
        for (int j=0;j<9;j++) {
            if (y[x[j][i]-1]==1) {
                cout<<"No";
                return 0;
            }
            else {
                y[x[j][i]-1]=1;
            }
        }
    }
    for (int a=0;a<3;a++) {
        for (int b=0;b<3;b++) {
            vector<bool> y(9);
            for (int i=0;i<3;i++) {
                for (int j=0;j<3;j++) {
                    int v=x[a*3+i][b*3+j];
                    if (y[v-1]==1) {
                        cout<<"No";
                        return 0;
                    } else {
                        y[v-1]=1;
                    }
                }
            }
        }
    }
    cout<<"Yes";
}
