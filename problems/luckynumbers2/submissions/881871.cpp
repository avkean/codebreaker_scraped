// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int main(){
    long long n;
    cin>>n;
    for(long long i=0;i<n;i++){
        long long a;
        cin>>a;
        if(a==1 or a==2 or a==3 or a==5 or a==6 or a==9 or a==10 or a==13 or a==17){
            cout<<"Unlucky\n";
        }
        else{
            cout<<"Lucky\n";
        }
    }
}