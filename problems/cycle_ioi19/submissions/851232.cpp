#include <bits/stdc++.h>

bool jump(int x);

void escape(int n){
    int lo = 0;
    int hi = n + 2;
    int pos = 0;

    while(lo < hi-1) {
        int mid = lo + (hi - lo)/2;
        int dif = (mid + n - pos)%n;
        pos = mid;
        if (jump(dif)) {
            lo =mid;
        } 
        else { 
            hi = mid; 
        }
        
    }
    int dif = (lo + n - pos )% n;
    jump(dif);
}