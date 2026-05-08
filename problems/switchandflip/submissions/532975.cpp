#include <bits/stdc++.h>
using namespace std;

#define add(x,y) (x + 1) % y

int N;
int num[200100];
int lst[200100];
int inv[200100];
bool visited[200100];
vector<vector<int>> cycles;
vector<pair<int,int>> swop;

void swapp(int i, int j){
    swop.push_back({lst[i],lst[j]});
    swap(lst[i],lst[j]);
}

int main(){

    scanf(" %d",&N);

    for(int i = 1; i <= N; i++){
        scanf(" %d",&inv[i]);
        lst[inv[i]] = i;
        visited[i] = false;
        num[i] = 0;
    }

    int k = -1;

    for(int i = 1; i <= N; i++){
        if(visited[i]) continue;
        if(lst[i] == i) k = i;
        if(lst[i] == i) continue;

        vector<int> v = {i};

        visited[i] = true;
        int p = lst[i];

        while(!visited[p]){
            visited[p] = true;
            v.push_back(p);
            p = lst[p];
        }

        cycles.push_back(v);
    }

    int p = k;
    if(p == - 1 && !cycles.empty()) p = cycles.back().back();

    while(cycles.size() >= 2){
        vector<int> v1 = cycles.back();
        cycles.pop_back();
        vector<int> v2 = cycles.back();
        cycles.pop_back();

        swop.push_back({lst[v1[0]],lst[v2[0]]});
        swap(lst[v1[0]],lst[v2[0]]);
        swapp(v1[1],v2[1]);

        swap(v1[1],v2[1]);

        for(int i = 0; i >= 2 - (int)v1.size(); i--){
            swapp(v1[(i + v1.size()) % v1.size() ], v1[(i - 1 + v1.size()) % v1.size()]);
        }

        for(int i = 0; i >= 2 - (int)v2.size(); i--){
            swop.push_back({ lst[v2[(i + v2.size()) % v2.size() ]], lst[v2[(i - 1 + v2.size()) % v2.size()]]  });
            swap(lst[v2[(i + v2.size()) % v2.size() ]], lst[v2[(i - 1 + v2.size()) % v2.size()]]);
        }
    }

    if(cycles.size() == 1){
        if(cycles[0].size() == N){
            vector<int> v1 = cycles[0];

            swapp(v1[2],v1[0]);
            swapp(v1[1],v1[0]);
            swap(v1[1],v1[2]);

            for(int i = 1; i >= 3 - (int)v1.size(); i--){
                swapp( v1[(i + N) % N ], v1[(i - 1 + N) % N] );
            }
        }
        else{
            vector<int> v1 = cycles[0];

            swapp(v1.back(),p);

            reverse(v1.begin(),v1.end());

            for(int i = 0; i < (int)v1.size() - 1;  i++){
                swapp(v1[i],v1[add(i,v1.size())]);
            }

            swapp(v1[v1.size() - 1], p);
        }
    }

    printf("%d\n",swop.size());

    for(pair<int,int> i : swop){
        printf("%d %d\n",i.first,i.second);
    }
}
/*
4
4 1 2 3
*/
