#include <bits/stdc++.h>
using namespace std;

int Q;
int num[500100];
int ans[500100];
int rep[500100];
bool lower[500100];
int parent[500100];
int h1,h2;
int cont = 1;

int main(){

    scanf(" %d",&Q);

    ans[1] = 0;
    num[1] = 0;
    rep[1] = -1;
    lower[1] = false;
    parent[1] = -1;

    for(int i = 0; i < Q; i++){
        scanf(" %d",&h1);
        scanf(" %d",&h2);

        if(h1 == 1){
            cont++;

            int temp = cont;
            int j = cont;

            ans[j] = 0;
            num[j] = 0;
            rep[j] = -1;
            lower[j] = false;
            parent[j] = h2;

            while(j != 1 && num[parent[j]] - 1 <= num[j] + (rep[j]>0) ){
                bool useful = false;

                ans[parent[j]] = max(ans[j], ans[parent[j]]);
                int eff = num[j] + (rep[j]>0);
                int p = parent[j];

                if(eff > num[p]){
                    if(eff == num[p] + 1){
                        if(rep[p] > 0) lower[p] = true;
                        else lower[p] = false;
                        if(rep[p] <= 0) useful = true;
                    }
                    else{
                        lower[p] = false;
                        useful = true;
                    }

                    num[p] = eff;
                    rep[p] = 0;
                }
                else if(eff == num[p]){
                    rep[p]++;
                    //if(p == 1) printf("e %d\n",cont);
                    if(rep[p] == 1) useful = true;
                }
                else if(eff == num[p] - 1){
                    lower[p] = true;
                }

                if(rep[p] >= 2) ans[p] = max(ans[p], num[p] * 2 + 2);
                else if(rep[p] == 1) ans[p] = max(ans[p], num[p] * 2 + 1);
                else if(lower[p] == true) ans[p] = max(ans[p], num[p] * 2);

                j = parent[j];
                temp = j;

                if(!useful) break;
            }

            j = temp;

            while(j != 1 && ans[parent[j]] < ans[j]){
                ans[parent[j]] = ans[j];
                j = parent[j];
            }
        }
        else{
            printf("%d\n",ans[h2]);
        }
    }

    /*for(int i = 1; i < 8; i++){
        printf("%d ",num[i]);
    }
    printf("\n");
    for(int i = 1; i < 8; i++){
        printf("%d ",rep[i]);
    }
    printf("\n");
    for(int i = 1; i < 8; i++){
        printf("%d ",ans[i]);
    }*/
}
/*
16
1 1
1 1
1 2
1 2
1 3
1 3
2 2
2 3
2 4
2 5
2 6
2 7
2 8
2 1
*/
