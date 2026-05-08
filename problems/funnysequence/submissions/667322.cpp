// Source: https://usaco.guide/general/io
#include <bits/stdc++.h>
using namespace std;
#define int long long
vector <int> FunnySequence (1000001);
void init (){
    FunnySequence[0] = 0;
    FunnySequence[1] = 1;
    for (int i = 2; i <= 1000000; i++){
        FunnySequence[i] = (i * i * i) + (int)sqrt(FunnySequence[i - 1]) + (int)sqrt(FunnySequence[i - 2]);
    }
}
long long query (int l, int r){
    return upper_bound(FunnySequence.begin(), FunnySequence.end(), r) - lower_bound(FunnySequence.begin(), FunnySequence.end(), l);
}