#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
    int N = 0;
    int pos_A = 0;
    int pos_B = 0;
    string dir_A = "right";
    string dir_B = "left";
    cin >> N >> pos_A >> pos_B; 
    int minutes = 0;
    while (pos_A != pos_B) {
        if (pos_A == N && dir_A == "right") {
            dir_A = "left";
        } else if (pos_A == N && dir_A == "left") {
            pos_A--;
        } else if (pos_A == 1 && dir_A == "left") {
            dir_A = "right";
        } else if (pos_A == 1 && dir_A == "right") {
            pos_A++;
        } else if (dir_A == "right") {
            pos_A++;
        } else {
            pos_A--;
        }
        for (int x = 0; x < 2; x++) {
            if (pos_B == N && dir_B == "right") {
                dir_B = "left";
            } else if (pos_B == N && dir_B == "left") {
                pos_B--;
            } else if (pos_B == 1 && dir_B == "left") {
                dir_B = "right";
            } else if (pos_B == 1 && dir_B == "right") {
                pos_B++;
            } else if (dir_B == "right") {
                pos_B++;
            } else {
               pos_B--;
            } 
        }
        minutes++;
    }
    cout << minutes;
}