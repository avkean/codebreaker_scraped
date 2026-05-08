#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
	cout.tie(0);
    int a;
    cin>>a;
    string s;
    cin>>s;
    stack<char> b;
    for (char c:s) {
        if (c=='(' or c=='[' or c=='{') {
            b.push(c);
        } else {
            if (b.empty()) {
                cout<<"Invalid";
                return 0;
            }
            char gaybriel=b.top();
            b.pop();
            if (((c==')' and gaybriel!='(') or (c==']' and gaybriel!='[') or (c=='}' and gaybriel!='{'))) {
                cout<<"Invalid";
                return 0;
            }
        }
    }
    if (b.empty())
        cout<<"Valid";
    else
        cout<<"Invalid";
}