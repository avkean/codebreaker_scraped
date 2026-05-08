#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int n;
    cin >> n;
    deque<char> nuke;
    
    for (int i = 0; i < n; ++i) {
        string action;
        cin >> action;
        
        if (action == "ADD_BACK" || action == "ADD_FRONT") {
            char x;
            cin >> x;
            if (action == "ADD_BACK") {
                nuke.push_back(x);
            } else {
                nuke.push_front(x);
            }
        } 
        else if (action == "SNIP_BACK" || action == "SNIP_FRONT") {
            int y;
            cin >> y;
            if (action == "SNIP_BACK") {
                while (nuke.size() > y + 1) {
                    nuke.pop_back();
                }
            } else {
                for (int j = 0; j <= y; ++j) {
                    nuke.pop_front();
                }
            }
        }
        else if (action == "QUERY") {
            int z;
            cin >> z;
            cout << nuke[z] << "\n";
        }
    }
    return 0;
}