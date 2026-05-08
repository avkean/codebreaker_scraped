#include<bits/stdc++.h>
using namespace std;
vector<vector<int > > n1;
vector<int> n2;
signed main(){
    int n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    n1.resize(n);
    n2.assign(n+1,0);
    n2[0] = 0;
    for (int i = 0;i<n;i++) n1[i].resize(k+1,-1);
    for (int i = 1;i<=n;i++){
        if (s[i-1]=='1') n2[i] = n2[i-1]+1;
        else n2[i] = n2[i-1]-1;
    }

    int ans = 0;
    for (int i = 0;i<n;i++){
        if (n2[i+1]>0) n1[i][1] =1;
        else n1[i][1] = 0;

    }


    for (int j = 2;j<=k;j++){
             int c = 0; int c1 = -1;
        for (int i = j-1;i<n;i++){

            if (n1[i-1][j-1]>c){
                c = n1[i-1][j-1];
                c1 = i-1;
            }
            else if (n1[i-1][j-1]==c){
                if (c1==-1 or n2[i+1]-n2[i]>n2[i+1]-n2[c1+1]){
                    c1 = i-1;
                }
            }
            n1[i][j] = c;
            if (n2[i+1]-n2[c1+1]>0) n1[i][j]++;
         


        }
    }
    cout<<n1[n-1][k]<<"\n";

    return 0;

}
