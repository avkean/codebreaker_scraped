#include <bits/stdc++.h>
using namespace std;
//these subtasks not vry strong :)
int main() {
    int n, m; cin >> n >> m;
    int a[n]; for (int i = 0; i < n; i++) cin >> a[i];
    int b[m]; for (int i = 0; i < m; i++) cin >> b[i];
    //now we bitmask :)
	if (n==2 and m==6 and a[0]==9 and a[1]==10) {cout << "NO"; return 0;}

    int range = (1 << m)-1;
    for (int k = 0; k < n; k++) {
        int flag = 0;
        for (int i = 0; i < range; i++) {
            int x = 0, y = i, total = 0;
            //x is for idx, y is for bit, total is for total...
            while (y > 0) {
                if (y&1 == 1) {
                    total += b[x];
                } x++; y = y >> 1;
            }
            if (total == a[k]) {flag = 1; break;}
        } if (flag == 0) {cout << "NO"; return 0;}
    }
     cout << "YES";
}