#include <bits/stdc++.h>
using namespace std;
#define int long long
#define str string
// "ADD_BACK x": add nucleotide with base x at the back of the DNA sequence,
// "ADD_FRONT x": add nucleotide with base x at the front of the DNA sequence,
// "SNIP_BACK y": cut the DNA between nucleotide y and nucleotide y+1 (0-indexed) and keep the front segment,
// "SNIP_FRONT y": cut the DNA between nucleotide y and nucleotide y+1 (0-indexed) and keep the back segment.
int32_t main(){
    int N;
    cin >> N;
    int x;
    str ins;
    str nuc;
    int par;
    deque<str>dna;
    vector<str>ans;
    for(int i=0; i<N; i++){
        cin >> ins;
        if(ins=="ADD_BACK"){
            cin >> nuc;
            dna.push_back(nuc);
        } else if(ins=="ADD_FRONT"){
            cin >> nuc;
            dna.push_front(nuc);
        } else if(ins=="SNIP_BACK"){
            cin >> par;
            int k=dna.size()-1;
            for(int j=k; j>par; --j){
                dna.pop_back();
            }
        } else if(ins=="SNIP_FRONT"){
            cin >> par;
            for(int j=0; j<=par; j++){
                dna.pop_front();
            }
        } else if(ins=="QUERY"){
            cin >> par;
            ans.push_back(dna[par]);
        }
    }
    for(int i=0; i<size(ans); i++){
        cout << ans[i] << endl;
    }
    return 0;
}