// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long x;
    while (cin >> x){
        if(x == 1){
            cout << "Hey ";
        }
        else if (x == 2){
            cout << "Ho ";
        }
        else{
            cout << "Nanyang ";
        }
    }
}