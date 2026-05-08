// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);cout.tie(0); 
	int N;
    long long prev,D,Ai;
    cin>>N;
    vector<long long> A(N);
    vector<long long> diff(N-1);
    cin>>prev;
    A[0] = prev;
    for (int i=1;i<N;++i){
        cin>>Ai;
        A[i] = Ai;
        diff[i-1] = Ai-prev;
        prev = Ai;
    }
    if (N==3){
        if (A[0]>=A[1]){
            if (A[1]-diff[1]>=0){
                cout<<1;
            } else cout<<2;
        } else cout<<3;
        return 0;
    }

    if (N == 4) {
        for (int i = 0; i<3; ++i){
            int ans = -1;
            for (int j = 1; j<4;++j){
                if (A[0]+j*diff[i]!=A[j]){
                    if (ans==-1){
                        ans = j;
                    } else {
                        ans = -1;
                        break;
                    }
                }
            }
            if (ans != -1){
                cout<<ans+1;
                return 0;
            }
        }
        cout<<1;
        return 0;
    }

    if (diff[0]==diff[1] || diff[0] == diff[2] || diff[0]==diff[3]){
        D = diff[0];
    } else if (diff[1]==diff[2] || diff[1]==diff[3]){
        D = diff[1];
    } else D = diff[2];

    for (int i = 0; i<diff.size()-1;++i){
        if (diff[i]!=D){
            if (A[i]+2*D==A[i+2]){
                cout<<i+2;
            } else cout << i + 1;
            return 0;
        }
    }
    cout<<N;
    
}
