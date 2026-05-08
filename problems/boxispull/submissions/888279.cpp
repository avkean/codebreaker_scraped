#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a,in;
    cin >> a;
    int x1, x2, y1, y2;
    for (int i = 0; i < a;  i++){
        cin >> x1 >> y1 >> x2 >> y2;
        if ((abs(y2-y1) == 0) || (abs(x2-x1) == 0)){
        cout << abs(x2-x1) + abs(y2-y1) << "\n";
        } else {
        cout << abs(x2-x1) + 2 + abs(y2-y1) << "\n";
        }
    }
    
    return 0;
}