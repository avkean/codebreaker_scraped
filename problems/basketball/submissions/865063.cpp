#include<bits/stdc++.h>

using namespace std;
int n,m,k;
vector<int> n1;
vector<pair<int,int> > n2;
signed main(){
    cin>>n;
    n1.resize(n);
    n2.resize(n);
    multiset<int> s1;
    for (int i = 0;i<n;i++) {cin>>n1[i];s1.insert(n1[i]);}
    for (int i = 0;i<n;i++){
        int a,b;
        cin>>a>>b;
        n2[i] = make_pair(b,a);
    }
    int a = 0;
    int b = 1e9;
    sort(n2.begin(),n2.end());
    int d = 0;
    while (b>a){
            multiset<int> s = s1;
        
         
        int x = (b+a)/2;
        bool hi = true;
        for (int i = 0;i<n;i++){

            multiset<int>::iterator j = s.lower_bound(n2[i].second-x);
            if (j== s.end() or *j>n2[i].first+x){hi = false;break;}
            s.erase(j);

        }
        if (!hi) a = x+1;
        else b = x;

    }
    cout<<a;


    return 0;
}