#include <bits/stdc++.h>
#include "cave.h"
using namespace std;

void exploreCave(int N) {
    vector<int> found(N,0);
    vector<bool> fixed(N,false);
    int D[N];                // here: D will be door -> switch

    for (int cur=0; cur<N; cur++){
        // set all unfixed switches to 0
        for (int i=0;i<N;i++){
            if (!fixed[i]){
                found[i] = 0;
            }
        }

        int x = tryCombination(found.data());
        int sw;
        if (x == cur){
            sw = 1;
        } else sw = 0;       // required state for door 'cur'

        int left = 0, right = N-1;
        while (left < right){
            int mid = (left + right) / 2;
            int cur_S[N];

            for (int i=0;i<N;i++){
                if (!fixed[i]){
                    if (left<=i && i<=mid){
                        cur_S[i] = sw;
                    } else cur_S[i] = !sw;
                } else {
                    cur_S[i] = found[i];
                }
            }

            int y = tryCombination(cur_S);

            if (y == cur){
                left = mid + 1;
            } else{
                right = mid;
            }
        }

        // left == right is the switch index for door 'cur'
        found[right] = sw;
        fixed[right] = true;
        D[cur] = right;                  // here: D[door] = switch
    }

    int AnsD[N];
    for (int door = 0; door < N; ++door) {
        int sw = D[door];                // switch controlling this door
        AnsD[sw] = door;                 // switch -> door
    }

    answer(found.data(), AnsD);
}
