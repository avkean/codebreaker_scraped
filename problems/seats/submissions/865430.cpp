#include<bits/stdc++.h>
#include "seats.h"
using namespace std;
int h,w;
vector<int> r;
vector<int> c;
vector<vector<int> > n1;
vector<int> d;
int delta(int x,int y){
    int ans = 0;
    vector<int> yay;
    yay.assign(8,0);
    if (x!=0 and n1[x-1][y]<n1[x][y]) {yay[1]++;}

    if (x!=0 and y!=0 and n1[x-1][y-1]<n1[x][y]) {yay[0]++;}

    if ((x!=0 and y!=w-1) and n1[x-1][y+1]<n1[x][y]) {yay[2]++;}

    if (y!=0 and n1[x][y-1]<n1[x][y]) {yay[3]++;}

    if (y!=w-1 and n1[x][y+1]<n1[x][y]){yay[4]++;}

    if (x!=h-1 and y!=0 and n1[x+1][y-1]<n1[x][y]) {yay[5]++;}


    if (x!=h-1 and n1[x+1][y]<n1[x][y]) {yay[6]++;}


    if ((x!=h-1 and y!=w-1) and n1[x+1][y+1]<n1[x][y]) {yay[7]++;}
    int a1 = yay[1]+yay[0]+yay[3];
    int a2 = yay[1]+yay[2]+yay[4];
    int a3 = yay[3]+yay[5]+yay[6];
    int a4 = yay[4]+yay[6]+yay[7];
    if (a1%2==0) ans++;
    else ans--;
    if (a2%2==0) ans++;
    else ans--;
    if (a3%2==0) ans++;
    else ans--;
    if (a4%2==0) ans++;
    else ans--;
    return ans;
}
pair<int,int> f(pair<int,int>a,pair<int,int> b){
    if (a.first==b.first) return make_pair(a.first,a.second+b.second);
    if (a.first>b.first) return b;
    return a;
}
struct node{
    int s,e,m,lazy;
    pair<int,int> val;
    node *l,*r;
    node(int _s,int _e):
        s(_s),e(_e),m((_s+_e)/2),val(),lazy(0){
            if (s!=e){
            l = new node(s,m);
            r = new node(m+1,e);
            val = make_pair(0,1);
            }
            else val = make_pair(0,1);
        }
    void update(int x,int y, int k){
        if (y<s or x>e) {return;}
        if ((s>=x and y>=e)){

            val.first+=k;
            lazy+=k;
            return;
        }
        prop();
        r->update(x,y,k);

        l->update(x,y,k);
        val = f(l->val,r->val);
    }
    pair<int,int> query(int x, int y){

        if (y<s or x>e) return make_pair(1e9,0);
        if (s>=x and y<=e){
            return val;
        }
        prop();
        return f(l->query(x,y),r->query(x,y));
    }
    void prop(){
        if (lazy==0 or s==e) return;
        l->val.first+=lazy;
        l->lazy+=lazy;
        r->val.first+=lazy;
        r->lazy+= lazy;
        lazy = 0;
    }

}*root;
void give_initial_chart(int H, int W, std::vector<int> R, std::vector<int> C) {
  r = R;
  c = C;
  h = H;
  w = W;
  d.resize(H*W-1);
  root = new node(0,H*W-1);
  n1.resize(H);
  for (int i = 0;i<H;i++) n1[i].resize(W);
  for (int i = 0;i<R.size();i++){
    n1[R[i]][C[i]] = i;
  }




    for (int i = 0;i<R.size();i++){
            int x = delta(R[i],C[i]);
     
    root->update(i,H*W-1,x);
    d[i] = x;

    }


}

int swap_seats(int a, int b) {
    int x = r[a];
    int y = c[a];


    swap(c[a],c[b]);
    swap(r[a],r[b]);
    swap(n1[r[a]][c[a]],n1[r[b]][c[b]]);
    x = r[a];
    y= c[a];

    for (int i = -1;i<2;i++){
        for (int j = -1;j<2;j++){
            int x1 = x+i;
            int y1 = y+j;
      
            if (x1<0 or y1<0 or x1>=h or y1>=w ) {continue;}
       
            int x2 = delta(x1,y1);
            root->update(n1[x1][y1],h*w-1,d[n1[x1][y1]]*(-1));
            root->update(n1[x1][y1],(h*w-1),x2);
            d[n1[x1][y1]] = x2;

        }
    }
     x = r[b];
     y = c[b];


    for (int i = -1;i<2;i++){
        for (int j = -1;j<2;j++){
            int x1 = x+i;
            int y1 = y+j;
            if (x1<0 or y1<0 or x1>=h or y1>=w) continue;
            int x2 = delta(x1,y1);
    
            root->update(n1[x1][y1],h*w-1,-1*d[n1[x1][y1]]);
            root->update(n1[x1][y1],(h*w)-1,x2);
            d[n1[x1][y1]]=x2;

        }
    }

  return root->query(0,h*w-1).second;
}