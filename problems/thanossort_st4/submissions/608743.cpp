#include "thanossort.h"
#include <bits/stdc++.h>
using namespace std;
int curlong = 1;
int ans = 0;

inline int __log2(int x) {return 31 - __builtin_clz(x);}

int thanosSort(int N){
    int curr = -1;
    int prev = -1;
    for (int x=1;x<=N;x++){
        prev = curr;
        curr=nextInt();
        if(curr >= prev){
            curlong++;
        }
        else{
            curlong = 1;
        }
        int ret1 = (1<<__log2(curlong));
        int ret2 = (x&-x);
        ans = max(ans, min(ret1, ret2));
    }

    return ans;
}
