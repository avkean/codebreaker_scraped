#include "lemon.h"
#include <bits/stdc++.h>
using namespace std;

string conv(int numbits, int num) {
    string ans = "";
    for (int i = numbits-1; i >= 0; i--) {
        ans += '0'+((num&(1<<i))>0);
    }
    return ans;
}
int conv(string s, int start, int end) {
    int ans = 0;
    for (int i = start; i <= end; i++) {
        ans += ((s[i]-'0')>0)<<(end-i);
    }
    return ans;
}
int numbits(int x) {
    int ans = 0;
    while(x>0) {
        ans += x%2;
        x/=2;
    }
    return ans;
}
const int k = 1434; //this is for changing in case the rng fails :(
const int MAXTRY = 4;

namespace st3 {
    int randperm[512];
    int y;
    int idtopos[501];
    int poss[512];
    int lemon; //not found yet
    int xorval;
    string init(vector<int> p) {
        xorval = 0; lemon = -1;
        mt19937 rng;
        for (int i = 1; i <= 500; i++) {
            idtopos[p[i]] = i;
            poss[i] = p[i];
        }
        y = -1;
        for (int id = 0; id < (1<<MAXTRY); id++) {
            rng.seed(id*k);
            for (int i = 1; i < 512; i++) randperm[i] = i;
            //now take the uniform shuffle with rng
            shuffle(randperm+1, randperm+512, rng);
            //now they are all distinct! yay!
            //2: you want the last 10 to form a complete xor
            int ok[512]; memset(ok,0,sizeof(ok));
            ok[0] = 1;
            for (int i = 491; i <= 500; i++) {
                for (int j = 0; j < 512; j++) {
                    if (ok[j]==1) {ok[j^randperm[p[i]]]=1;}
                }
            }
            int total = 0; for (int i = 0; i < 512; i++) total += ok[i];
            if (total != 512) continue;
            //3: next you want to find the pos of y
            int find = 0; for (int i = 491; i <= 500; i++) find ^= randperm[p[i]];
            for (int i = 1; i <= 490; i++) {
                if (randperm[p[i]] == find) y = i;
            }
            if (y != -1) return conv(MAXTRY,id)+"000000";
        }
        return "";
    }
    int touse;
    bool receive_fruit(int id, bool is_lemon) {
        int pos = idtopos[id];
        if (is_lemon) {
            lemon = pos;
            xorval ^= randperm[id];
            //now we want to find those to use.
            for (int x = 0; x < (1<<10); x++) {
                int cur = 0;
                for (int j = 0; j < 10; j++) {
                    if (x&(1<<j)) {
                        cur ^= randperm[poss[j+491]];
                    }
                }
                if (cur == xorval) touse = x;
            }
            return false;
        }
        if (pos == y) {
            if (lemon == -1) {xorval ^= randperm[poss[y]]; return true;}
            else {return false;}
        }
        else if (pos >= 491) {
            //here we are at the ending stage. ignore for now.
            if (lemon == -1 || lemon > 490) {
                if (is_lemon) return false;
                else return true;
            }
            //or else: we want to use the touse function
            return (touse&(1<<(pos-491)))>0;
        }
        else {
            return false;
        }
    }
    int answer(string b, vector<int> uneaten) {
        if (b=="") return 1; //failed rng.
        int id = conv(b,0,MAXTRY-1);
        mt19937 rng;
        rng.seed(id*k);
        int randperm[512];
        for (int i = 1; i < 512; i++) randperm[i] = i;
        //now take the uniform shuffle with rng
        shuffle(randperm+1, randperm+512, rng);
        int eaten[501]; memset(eaten,0,sizeof(eaten));
        for (auto i:uneaten) {
            eaten[i] = 1;
        }
        //first xor them all
        int cur = 0;
        int x = 0;
        for (int i = 1; i <= 500; i++) if (eaten[i] == 0) {x++;cur ^= randperm[i];}
        //if it is, then you want to find the idx from 491 to 500.
        //you have the xor of all 10 to be 0
        //you have the xor of all of them to be equal to the idx of it. thus, we need randperm to be all distinct.
        for (int i = 1; i <= 500; i++) if (randperm[i] == cur) return i;
        return 1; //not found again

    }
}

namespace st1 {
    int idtopos[501];
    int rank[501];
    int lemon;
    vector<pair<int,int>> mp(496);
    vector<int> vec;
    string init(vector<int> p) {
        lemon = -1;
        for (int i = 1; i <= 500; i++) {
            idtopos[p[i]]= i ;
            rank[i] = -1;
        }
        //we use the last 32!
        string ans = "";
        for (int i = 501-32; i <= 500; i++) {
            ans += conv(9, p[i]);
        }
        int idx = 0;
        for (int i = 501-32; i <= 500; i++) {
            for (int j = i+1; j <= 500; j++) {
                mp[idx] = {p[i], p[j]};
                idx++;
            }
        }
        sort(mp.begin(), mp.end());
        vec.clear();
        for (int i=1; i<=468; i++) vec.push_back(p[i]);
        sort(vec.begin(), vec.end());
        for (int i=0; i<vec.size(); i++) rank[vec[i]]=i;
        return ans;
    }
    bool receive_fruit(int id, bool is_lemon) {
        if (lemon == -1) {
            if (is_lemon) lemon = id;
            return false; //no eating!
        }
        if (idtopos[lemon] <= 468) {
            return (id == mp[rank[lemon]].first || id==mp[rank[lemon]].second);
        }
        else return (idtopos[id] == idtopos[lemon]+1);
    }
    int answer(string b, vector<int> uneaten) {
        int nums[32];
        int loc[501]; for (int i = 0; i < 501; i++) loc[i] = -1;
        for (int i = 0; i < 32; i++) {
            nums[i] = conv(b, i*9, i*9+8);
            loc[nums[i]] = i;
        }
        int eaten[501]; memset(eaten,0,sizeof(eaten));
        for (auto i:uneaten) eaten[i] = 1;
        vector<int> yum; for (int i = 1; i <= 500; i++) if (eaten[i] == 0) yum.push_back(i);

        if (yum.size() == 0) return nums[31];
        if (yum.size() == 1) return nums[loc[yum[0]]-1];

        // Lemon in first 468: rebuild mp and rank matching init's logic
        vector<pair<int,int>> mp;
        for (int i=0; i<32; i++)
            for (int j=i+1; j<32; j++)
                mp.push_back({nums[i], nums[j]});
        sort(mp.begin(), mp.end());

        // Rebuild rank: sort first-468 fruits (those not in last 32)
        vector<int> first468;
        for (int i = 1; i <= 500; i++)
            if (loc[i] == -1) first468.push_back(i);
        sort(first468.begin(), first468.end());

        int rank468[501]; memset(rank468, -1, sizeof(rank468));
        for (int i = 0; i < (int)first468.size(); i++)
            rank468[first468[i]] = i;

        int elo = min(yum[0],yum[1]), ehi = max(yum[0],yum[1]);
        for (int i : first468) {
            int r = rank468[i];
            if (min(mp[r].first, mp[r].second) == elo &&
                max(mp[r].first, mp[r].second) == ehi)
                return i;
        }
    }
}

namespace st2 {
    int randperm[512];
    int idtopos[501];
    int poss[512];
    int lemon; //not found yet
    int xorval;
    string init(vector<int> p) {
        xorval = 0; lemon = -1;
        mt19937 rng;
        for (int i = 1; i <= 500; i++) {
            idtopos[p[i]] = i;
            poss[i] = p[i];
        }
        for (int id = 0; id < (1<<MAXTRY); id++) {
            rng.seed(id*k);
            for (int i = 0; i < 512; i++) randperm[i] = i;
            //now take the uniform shuffle with rng
            shuffle(randperm, randperm+512, rng);
            //now they are all distinct! yay!
            //2: you want the last 10 to form a complete xor
            int ok[512]; memset(ok,0,sizeof(ok));
            for (int i = 0; i < (1<<10); i++) {
                int val = 0;
                for (int j = 0; j < 10; j++) {
                    if (i&(1<<j)) val ^= randperm[p[j+491]];
                }
                if (numbits(i) < 9) ok[val] = 1;
            }
            int total = 0; for (int i = 0; i < 512; i++) total += ok[i];
            if (total != 512) continue;
            //3: next you want to find the pos of y
            int find = 0; for (int i = 491; i <= 500; i++) find ^= randperm[p[i]];
            return conv(MAXTRY,id)+conv(9,find);
        }
        return "";
    }
    int touse;
    bool receive_fruit(int id, bool is_lemon) {
        int pos = idtopos[id];
        if (is_lemon) {
            lemon = pos;
            xorval ^= randperm[id];
            //now we want to find those to use.
            for (int x = 0; x < (1<<10); x++) {
                int cur = 0;
                for (int j = 0; j < 10; j++) {
                    if (x&(1<<j)) {
                        cur ^= randperm[poss[j+491]];
                    }
                }
                if (cur == xorval && numbits(x) < 9) touse = x;
            }
            return false;
        }
        if (pos >= 491) {
            //here we are at the ending stage. ignore for now.
            if (lemon == -1 || lemon > 490) {
                if (is_lemon) return false;
                else return true;
            }
            //or else: we want to use the touse function
            return (touse&(1<<(pos-491)))>0;
        }
        else {
            return false;
        }
    }
    int answer(string b, vector<int> uneaten) {
        if (b=="") return 1; //failed rng.
        int id = conv(b,0,MAXTRY-1);
        int xorr = conv(b,MAXTRY, MAXTRY+8);
        mt19937 rng;
        rng.seed(id*k);
        int randperm[512];
        for (int i = 0; i < 512; i++) randperm[i] = i;
        //now take the uniform shuffle with rng
        shuffle(randperm, randperm+512, rng);
        int eaten[501]; memset(eaten,0,sizeof(eaten));
        for (auto i:uneaten) {
            eaten[i] = 1;
        }
        //first xor them all
        int cur = 0;
        int x = 0;
        for (int i = 1; i <= 500; i++) if (eaten[i] == 0) {x++;cur ^= randperm[i];}
        //if it is, then you want to find the idx from 491 to 500.
        //you have the xor of all 10 to be 0
        if (uneaten.size() == 492) {
            cur ^= xorr;
        }
        //you have the xor of all of them to be equal to the idx of it. thus, we need randperm to be all distinct.
        for (int i = 1; i <= 500; i++) if (randperm[i] == cur) return i;
        return 1; //not found again

    }
}

int sub;
string init(int subtask, int n, std::vector<int> p){
    sub = subtask;
    if (subtask == 1) return st1::init(p);
    if (subtask == 2) return st2::init(p);
    if (subtask == 3) return st3::init(p);
}

bool receive_fruit(int id, bool is_lemon){
    if (sub == 1) return st1::receive_fruit(id,is_lemon);
    if (sub == 2) return st2::receive_fruit(id,is_lemon);
    if (sub == 3) return st3::receive_fruit(id,is_lemon);
}

int answer(int subtask, int n, std::string b, std::vector<int> uneaten){
    if (subtask == 1) return st1::answer(b,uneaten);
    if (subtask == 2) return st2::answer(b,uneaten);
    if (subtask == 3) return st3::answer(b,uneaten);
}