#include <bits/stdc++.h>
using namespace std;

vector<array<int,3>> defenses;
vector<array<int,4>> spells;
int M, N;

int checkCombination(int id){
    array<int,100> field = {0};
    int totalCost = 0;
    for(int i = 0; i<M; i++){
        int mask = pow(2,i);
        
        int masked = id&mask;
        if(masked == 0){
            //ith digit in binary is 0
        } else {
            //cout << i;
            //ith digit in binary is 1
            for(int j = spells[i][0]-1; j < spells[i][1]; j++){
                field[j] += spells[i][2];
            }
            totalCost += spells[i][3];
        }
    }
    //cout << "/";

    //check is defenses are all down
    bool defDown = true;
    for(int i = 0; i<N; i++){
        //cout << defenses[i][2];
        for(int j = defenses[i][0]-1; j < defenses[i][1]; j++){
            
            if(field[j] < defenses[i][2]){
                //not destroyed
                defDown = false;
                //cout << id << "F" << i << "," << j << " ";
                break;
            }
        }
    }
    if(defDown){
        //cout << id << "T" << totalCost << " ";
        return totalCost;
    } else {
        return 1000000;
    }
}

int main(){
    
    cin >> N;
    cin >> M;
    
    for(int i = 0; i < N; i++){
        //init defs
        int S, T, C;
        cin >> S >> T >> C;
        array<int,3> entry = {S, T, C};
        defenses.push_back(entry);
        
    }
    for(int i = 0; i < M; i++){
        //init spells
        int A, B, P, D;
        cin >> A >> B >> P >> D;
        array<int,4> entry = {A, B, P, D};
        spells.push_back(entry);
    }
    //cout << "finish init, ";
    //brute force
    int minCost = 1000000;
    for(int i = 0; i < pow(2,M); i++){
        int value = checkCombination(i);
        
        if(value<minCost){
            minCost = value;
            //cout << minCost << " "<< i << ", ";
        }
        //cout << i;
    
    }
    //cout << "finish";
    cout << minCost;
    
}