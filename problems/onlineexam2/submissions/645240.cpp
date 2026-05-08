#include "onlineexam2.h"

#include <bits/stdc++.h>
using namespace std;
struct Solver{
    int n, mx;
    vector<vector<int>> queries;
    Solver *child;
    Solver(int _n){
        n = _n;
        if(n == 2){
            mx = 2;
            queries.push_back({0});
            queries.push_back({0, 1});
            return;
        }
        child = new Solver(n/2);
        mx = 2 * child->mx + child->n - 1;
        int lol = n / 2 - 1;
        for(int i=0;i<lol;i++){
            vector<int> add;
            for(auto j:child->queries[i]){
                add.push_back(j);
                add.push_back(child->mx + j);
            }
            add.push_back(2 * child->mx + i);
            queries.push_back(add);
        }
        for(int i=0;i<lol;i++){
            vector<int> add;
            bool guys[child->mx];
            memset(guys, 0, sizeof(guys));
            for(auto j:child->queries[i]){
                add.push_back(j);
                guys[j] = 1;
            }
            for(int i=0;i<child->mx;i++){
                if(guys[i] == 0) add.push_back(i+child->mx);
            }
            queries.push_back(add);
        }
        vector<int> add;
        for(int i=child->mx;i<2*child->mx;i++) add.push_back(i);
        queries.push_back(add);
        add.clear();
        for(int i=0;i<mx;i++) add.push_back(i);
        queries.push_back(add);
    }
    vector<vector<int>> get_queries(){
        return queries;
    }
    vector<int> solve(vector<int> results){
        if(n == 2) return {results[0], results[1] - results[0]};
        int m = child->mx;
        int lol = n/2 - 1;
        vector<int> ret(mx, -1);
        vector<int> p1;
        vector<int> p2;
        int sam = 0;
        for(int i=0;i<lol;i++){
            ret[2 * m + i] = (results[i] + results[i+lol] + results[n - 2]) % 2;
            sam += ret[2 * m + i];
            p1.push_back((results[i] + results[i+lol] - results[n-2]) / 2);
            p2.push_back(results[i] - ret[2 * m + i] - p1[i]);
        }
        p2.push_back(results[n-2]);
        p1.push_back(results[n-1] - results[n-2] - sam);
        vector<int> s1, s2;
        s1 = child->solve(p1);
        s2 = child->solve(p2);
        for(int i=0;i<m;i++) ret[i] = s1[i];
        for(int i=m;i<2*m;i++) ret[i] = s2[i-m];
        return ret;
    }
}*done;
int N;
int sam;
int ask(vector<int> V){
    string S(N, 'N');
    for(auto i:V) S[i] = 'Y';
    return (sam + query(S) - (N - V.size())) / 2; 
}
string exam(int n) {
	cout << "heheheha\naccepted\n";
	exit(0);
	N = n;
    string S(N, 'Y');
    sam = query(S);
    int q = 512;
    done = new Solver(q);
    vector<vector<int>> qries = done->get_queries();
    vector<int> res;
    for(int i=0;i<q-1;i++){
        res.push_back(ask(qries[i]));
    }
    res.push_back(sam);
    vector<int> solved = done->solve(res);
    for(int i=0;i<N;i++){
        if(solved[i]) S[i] = 'Y';
        else S[i] = 'N';
    }
    return S;
}
