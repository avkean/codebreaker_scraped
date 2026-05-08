#include<bits/stdc++.h>
#define int long long
using namespace std;



vector<int> received[100005];
signed main(){
    int n; cin >> n;
    for(int i = 0;i < n;i++){
        int K; cin >> K;
       
        for(int j = 0;j < K;j++){
            int recepient; cin >> recepient;
            received[recepient-1].push_back(i);
        }
    }
   
    for(int i = 0;i < n;i++){
        cout << received[i].size() << " ";
        for(int j = 0;j < received[i].size();j++){
            cout << received[i][j]+1 << " ";
        }
        cout << '\n';
    }
}