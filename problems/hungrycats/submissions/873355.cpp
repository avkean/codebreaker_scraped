/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
    int n; cin >> n;
    int a[n];
    for(int i = 0; i < n; i++)cin >> a[i];
    bool neg = false, pos=false;
    for(int i = 0; i < n; i++){
        if(a[i]>0)pos=true;
    else if(a[i]<0)neg=true;
    }
    if(pos&&neg)cout << "Yes";
    else{
        bool p = true;
        for(int i = 1; i < n; i++){
            if(a[i]>a[i-1]){
                p=false;
            }
        }
        cout << ((p)?"Yes":"No");
    }

    return 0;
}