#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
	int N,M,x;
    cin>>N>>M;
    int arr[N];
    int ans[N];
    unordered_set<int> s;
    for(int i = 0; i<N; i++){
        cin>>arr[i];
    }
    for(int i= 0; i<N; i++){
        s.insert(arr[i]);
        ans[i] = s.size();
    }
    for(int i = 0; i<M; i++){
        cin>>x;
        cout<<ans[x-1]<<" ";
    }
   }
    