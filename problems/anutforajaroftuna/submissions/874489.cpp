#include<bits/stdc++.h>
using namespace std;
vector< pair<int,int> >  n1;
vector<int> n2;
signed main(){
    int n;
    cin>>n;
    vector<int> A;
    vector<int> B;
    A.resize(n);
    B.resize(n);
    int t = 1;
    int t1 = 0;
    for (int i = 0;i<n;i++) {cin>>A[i];t1+=A[i];}
    for (int i = 0;i<n;i++) {cin>>B[i];t+=B[i];}

	n1.assign(t,make_pair(1e9,1e9));
    n1[0]= make_pair(0,0);
    for (int i = 0;i<n;i++){
        for (int j = t-1;j>=0;j--){
            n1[j].second+=A[i];
            if (j>=B[i] and n1[j-B[i]].first!= 1e9){
				pair<int,int> x = n1[j-B[i]];
				x.first++;
				n1[j] = min(n1[j],x);
            }
        }

    }
    pair<int,int> ans = make_pair(1e9,1e9);
    for (int i = t1;i<n1.size();i++){

        ans = min(ans,n1[i]);
    }
    cout<<ans.first<<" "<<ans.second<<"\n";
    return 0;
}