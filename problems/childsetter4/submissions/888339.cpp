#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin>>n;
    vector<string> a,b;
    for(int i=0; i<n; i++){
        string temp1, temp2; cin>>temp1>>temp2;
        a.push_back(temp2);
        b.push_back(temp1);
    }
    for(int i=0; i<n; i++){
        cout<<a[i]<<' '<<b[i]<<'\n';
    }
}