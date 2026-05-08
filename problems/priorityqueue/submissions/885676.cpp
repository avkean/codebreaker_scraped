#include <bits/stdc++.h>
using namespace std;

int main(){
    cin.tie(0);ios::sync_with_stdio(0);
    priority_queue<long long> fb;
    long long input,amt;
    cin >> amt;
    for(long long i=0;i<amt;i++){
        cin >> input;
        if(input == 1){
            fb.pop();
        }
        else if(input == 2){
            cin >> input;
            fb.push(input);
        }
        else if(input == 3){
            cout << fb.size() << '\n';
        }
        else{
            cout << fb.top() << '\n';
        }
    }
}