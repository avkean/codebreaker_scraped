#include<bits/stdc++.h>
using namespace std;

int c[100005];
int segtree = 0;

int main(){
    int n;
    cin >> n;
    for(int i = 0;i<n;i++){
        cin >> c[i];
    }
    set<int>prevset;
    set<int>currset;
    for(int i = 0;i<n;i++){
        currset.insert(c[i]);
        if(prevset.find(c[i]) != prevset.end()){
            prevset.erase(c[i]);
        }
        if(prevset.size() == 0){
           for(auto x:currset){
                prevset.insert(x);
           } 
           segtree++;
        }
    }
    cout << segtree;
}
//11
//1 1 1 2 2 2 1 1 2 1 2 4 2 4 3 3 2 2 1 2 3
//6
