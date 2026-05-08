#include<bits/stdc++.h>
using namespace std;
vector<int> primes;
bitset<1000001> n1;
bitset<1000001> n2;
bitset<1000001> n3;
vector<int> n4;
vector<int> ans;
void dfs(int x){

    for (int i = 0;i<primes.size();i++){

        if (primes[i]*x<=1000000 and n3[primes[i]*x]==0) {
                if (n1[primes[i]*x]==1) {ans.push_back(primes[i]*x);}
                n3[primes[i]*x] = 1;
        dfs(primes[i]*x);
        }
        if (primes[i]*x>1000000) break;
    }

}
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin>>n;
    n4.assign(1000001,0);
    for (int i = 0;i<n;i++){
        int x;
        cin>>x;
        n1[x] = 1;
        n4[x]++;
    }
    for (int i = 2;i<1001;i++){
        if (n2[i]==0){
         
            for (int j = i*2;j<1000001;j=j+i) n2[j] = 1;
        }
    }
    for (int i = 2;i<1000001;i++){
        if (n2[i]==0) primes.push_back(i);
    }
    for (int i = 2;i<1000001;i++){
        if (n3[i]==0){
            if (n1[i]==1) ans.push_back(i);
            n3[i] = 1;
            dfs(i);
        }
    }
    for (int i =0;i<ans.size();i++) {
            for (int j = 0;j<n4[ans[i]];j++) cout<<ans[i]<<"\n";
    }


    return 0;
}
