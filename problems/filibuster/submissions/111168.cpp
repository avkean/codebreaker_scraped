#include <bits/stdc++.h> ///bruh
using namespace std;

struct RNG{
    typedef unsigned long long ull;
    ///taken from http://prng.di.unimi.it/xoshiro256plusplus.c
    ull s[4];

    RNG(ull a, ull b, ull c, ull d){
        ///please seed this with something legit
        s[0]=a,s[1]=b,s[2]=c,s[3]=d;
		
		for (int x=0;x<(1<<10);x++) next();
    }

    static inline ull rotl(const ull x, int k){
        return (x << k) | (x >> (64 - k));
    }


    ull next() {
        const ull result = rotl(s[0] + s[3], 23) + s[0];

        const ull t = s[1] << 17;

        s[2] ^= s[0];
        s[3] ^= s[1];
        s[1] ^= s[2];
        s[0] ^= s[3];

        s[2] ^= t;

        s[3] = rotl(s[3], 45);

        return result;
    }
} rng=*new RNG(274290,264525,151430,275877); ///nice


int base[30]; ///hash for each letter
const int MOD=1000000007; ///maybe need 2 mod if sway
const long long P=179424673;
long long powP[500005]; ///P^x

///stuff for hashing

struct str{
    string s;
    vector<int> h;

    str(){}

    str(string _s){
        s=_s;
        h.push_back(base[s[0]-'a']);
        for (int x=1;x<s.size();x++){
            h.push_back((h.back()*P+base[s[x]-'a'])%MOD);
        }
    }

    int roll(int i){ ///[0,i]
        return h[i];
    }

    int roll(int i,int j){ ///[i,j]
        if (i==0) return roll(j);
        return (h[j]-(h[i-1]*powP[j-i+1])%MOD+MOD)%MOD;
    }
};

string s;

int n;
str leak;

int pre[500005];
string st[500005];

///i guess i need to implement a trie for more score zzz
int startpos[500005]; ///where something ends
int trie[500005][26];
int best[500005];
int __INDEX=1; ///i like this variable

vector<int> speech; ///stores the speech in lexi order
int tkdecomp[500005][20];
int hash_val[500005];
int depth[500005];
int ch[500005];

void dfs(int i){
    if (best[i]!=-1) speech.push_back(i);
	
	int curr;
	for (int x=0;x<26;x++){
		if (trie[i][x]==-1) continue;
		
		curr=tkdecomp[trie[i][x]][0]=i;
		for (int y=0;tkdecomp[curr][y]!=-1;y++){
			curr=tkdecomp[trie[i][x]][y+1]=tkdecomp[curr][y];
		}
		
		hash_val[trie[i][x]]=(hash_val[i]*P+base[x])%MOD;
		depth[trie[i][x]]=depth[i]+1;
		ch[trie[i][x]]=x;
		dfs(trie[i][x]);
	}
}

int mov(int i,int j){ ///move pointer i by j steps
	for (int x=19;~x;x--){
		if (j&(1<<x)) i=tkdecomp[i][x];
	}
	return i;
}

struct Q{
	int l,r;
	int index;
	
	Q(int a, int b, int c){
		l=a,r=b,index=c;
	}
	
	bool operator < (const Q &i) const{
		int hi=min(r-l,i.r-i.l);
        if (leak.roll(l,l+hi)==leak.roll(i.l,i.l+hi)) return r-l<i.r-i.l;

        if (leak.roll(l,l)!=leak.roll(i.l,i.l)) return leak.s[l]<leak.s[i.l];

        int lo=0,mi;

        while (hi-lo>1){
            mi=hi+lo>>1;

            if (leak.roll(l,l+mi)==leak.roll(i.l,i.l+mi)) lo=mi;
            else hi=mi;
        }

        return leak.s[l+hi]<leak.s[i.l+hi];
	}
	
	bool operator >= (const int &pos) const{
		int hi=min(depth[pos],r-l+1);
		int curr=mov(pos,depth[pos]-hi);
		
		if (hash_val[curr]==leak.roll(l,l+hi-1)) return depth[pos]<=hi;
		
		for (int x=19;~x;x--){
			if (tkdecomp[curr][x]>0 && hash_val[tkdecomp[curr][x]]!=leak.roll(l,l+depth[tkdecomp[curr][x]]-1)){
				curr=tkdecomp[curr][x];			
			}
		}
		
		//cerr<<"cmp: "<<l<<" "<<r<<": "<<pos<<endl;
		//cerr<<"LCP: "<<depth[curr]<<endl;
		
		return leak.s[l+depth[curr]-1]-'a'>=ch[curr];
	}
};


vector<Q> queries;
int __ans[300005]; ///holds final answer

int main(){
    powP[0]=1;
    for (int x=1;x<500005;x++) powP[x]=(powP[x-1]*P)%MOD;

    for (int x=0;x<26;x++) base[x]=rng.next()%MOD;
    ///ok ignore this it works

    cin>>s;
    leak=*new str(s);

    cin>>n;
	
    for (int x=1;x<=n;x++){
        cin>>pre[x]>>st[x];
    }
	
	memset(best,-1,sizeof(best));
    memset(trie,-1,sizeof(trie));
	memset(tkdecomp,-1,sizeof(tkdecomp));

    int curr;
    ///actually need to build the trie now
    for (int x=1;x<=n;x++){
        curr=startpos[pre[x]];
        for (int y=0;y<st[x].size();y++){
            if (trie[curr][st[x][y]-'a']==-1) trie[curr][st[x][y]-'a']=__INDEX++;
            curr=trie[curr][st[x][y]-'a'];
        }
        if (best[curr]==-1) best[curr]=x;
        startpos[x]=curr;
    }
	
	dfs(0);
	
	int q,a,b;
	
	cin>>q;
	for (int x=0;x<q;x++){
		cin>>a>>b;
		a--,b--;
		queries.push_back(*new Q(a,b,x));
	}	

	sort(queries.begin(),queries.end());
	
	auto qit=queries.begin();
	auto sit=speech.begin();
	
	curr=-1;
	while (qit!=queries.end()){
		while (sit!=speech.end() && *qit>=*sit){
			curr=best[*sit];
			sit++;
		}
		
		__ans[(*qit).index]=curr;
		qit++;
	}
	
	for (int x=0;x<q;x++) cout<<__ans[x]<<endl;
}