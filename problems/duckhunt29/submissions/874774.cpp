#include "duckhunt29.h"

void finddist(int M, int N){
    int p[N];
    for(int i = 0; i < N; ++i){
        p[i] = query(1);
    }
    int cnt = 0, l = 1, r = M;
    while(l < r){
        int mid = (l+r)>>1;
        if(query(mid)*p[(cnt++)%N] == 1) l = mid+1;
        else r = mid-1;
    }
    query(l);
}