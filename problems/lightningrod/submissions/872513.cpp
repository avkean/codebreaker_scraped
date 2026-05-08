#include <bits/stdc++.h>
using namespace std;

static char ibuf[1<<23];
static int ipos=0,ilen=0;
inline char gc(){
    if(ipos==ilen){ilen=fread(ibuf,1,sizeof(ibuf),stdin);ipos=0;}
    return ibuf[ipos++];
}
inline int ri(){
    int x=0;char c=gc();
    while(c<'0'||c>'9')c=gc();
    while(c>='0'&&c<='9'){x=x*10+c-'0';c=gc();}
    return x;
}

const int MAXN=10000002;
static unsigned long long P[MAXN],T[MAXN];
static unsigned cnt[65536];
static unsigned char Yv[MAXN];

int main(){
    int n=ri();
    bool sub6=true;

    for(int i=0;i<n;i++){
        int x=ri(), y=ri();
        Yv[i]=(unsigned char)(y<=1?y:2);
        if(x!=i+1||y>1) sub6=false;
        // a = y-x, b = y+x. We want to sort descending by (a,b).
        // Encode as ~(a+1e9) and ~b so that ascending sort = descending original.
        // Use signed arithmetic for a+1e9 to avoid unsigned wraparound when x>y.
        unsigned ea=~(unsigned)(y-x+1000000000);
        unsigned eb=~((unsigned)y+(unsigned)x);
        // Pack into one uint64: ea in high 32 bits (primary key), eb in low 32 bits (secondary).
        P[i]=((unsigned long long)ea<<32)|eb;
    }

    // Subtask 6: X_i=i (1-indexed), Y_i in {0,1}.
    // A Y=1 building can only cover Y=0 buildings within index distance 1,
    // and cannot cover other Y=1 buildings. So:
    //   - every Y=1 building needs its own rod
    //   - a Y=0 building needs a rod unless it has an adjacent Y=1 neighbour
    if(sub6){
        int ans=0;
        for(int i=0;i<n;i++){
            if(Yv[i]==1){ans++;continue;}
            bool covered=(i>0&&Yv[i-1]==1)||(i+1<n&&Yv[i+1]==1);
            if(!covered)ans++;
        }
        printf("%d\n",ans);
        return 0;
    }

    // General case: find Pareto front of (a,b) = (y-x, y+x).
    // A building needs a rod iff no other building dominates it (a_i>=a_j AND b_i>=b_j).
    // Equivalently: sort by a descending, then sweep tracking max b seen so far.
    // A building is on the Pareto front iff its b exceeds all previously seen b values.
    //
    // We use 4-pass radix sort on the packed uint64 (ascending = descending original).

    for(int pass=0;pass<4;pass++){
        int shift=pass*16;
        memset(cnt,0,sizeof(cnt));
        for(int i=0;i<n;i++) cnt[(P[i]>>shift)&0xFFFF]++;
        unsigned s=0;
        for(int i=0;i<65536;i++){unsigned c=cnt[i];cnt[i]=s;s+=c;}
        for(int i=0;i<n;i++) T[cnt[(P[i]>>shift)&0xFFFF]++]=P[i];
        memcpy(P,T,(size_t)n*8);
    }

    // Sweep: count buildings where b strictly exceeds all previous b values.
    // Note: do NOT initialise maxEB to UINT_MAX as that equals ~0 = eb when b=0,
    // which would cause the first building with b=0 to be incorrectly skipped.
    int ans=0;
    unsigned maxEB;
    bool first=true;
    for(int i=0;i<n;i++){
        unsigned eb=(unsigned)P[i];
        if(first||eb<maxEB){ans++;maxEB=eb;first=false;}
    }
    printf("%d\n",ans);
}