#include <bits/stdc++.h>
using namespace std;

#define int long long

int32_t main() {
    int N;
    cin >> N;
    vector<int>a;
    for(int i = 0; i < N; i++){
        int x;
        cin >> x;
        // Let the current brick be of height X.
        // While there is at least 1 brick in the stack, he will remove the topmost brick from the stack if it is smaller than or equals to X. This process is repeated until there is no more bricks in the stack, or the topmost brick is larger than X.
        // Add the current brick of height X to the top of the stack.
        while(a.size()>=1){
            int temp;
            temp = a[a.size()-1];
            if (temp <= x){
                a.pop_back();
            }
            else {
                break;
            }
        }
        a.push_back(x);
    }
    for(int i = a.size()-1; i>=0; i--){
        cout << a[i] << '\n';
    }
}