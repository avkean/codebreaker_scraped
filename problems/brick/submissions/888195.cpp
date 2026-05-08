#include <bits/stdc++.h>
using namespace std;
#define int long long
// Let the current brick be of height X.
// While there is at least 1 brick in the stack, he will remove the topmost brick from the stack if it is smaller than or equals to X. This process is repeated until there is no more bricks in the stack, or the topmost brick is larger than X.
// Add the current brick of height X to the top of the stack.
int32_t main(){
    int N;
    cin >> N;
    vector<int>v;
    int x;
    for(int i=0; i<N; i++){
        cin >> x;
        int j=v.size()-1;
        while(v.size()>0 && x>=v[j]){
            v.pop_back();
            j-=1;
        }
        v.push_back(x);
    }
    reverse(v.begin(),v.end());
    for(int i=0; i<v.size(); i++){
        cout << v[i] << endl;
    }
    return 0;
}