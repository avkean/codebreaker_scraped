#include <bits/stdc++.h>
using namespace std;
#define int long long
pair<int,int> v[100005];
int c[100005];
long long n,q,price;
struct Data
{
    long long bb, rr, rb, br;
};
struct node
{
    int s,e, m = 0;
    Data val;
    node *l, *r;
    node(int _s, int _e)
    {
        s = _s, e = _e, m = (s+e)/2;
        if(s != e)
        {
            l = new node(s,m);
            r = new node(m+1, e);
        }
        val.bb = val.rr = val.rb = val.br = 1e18;
    }
    void upd(int p, int k){
    	if (s == e){
    		if(k == 0)
    		{
    		    val.bb = v[p].second;
    		    val.rr = v[p].first;
    		}else if(k == 1)
    		{
    		    val.rr = v[p].first;
    		    val.bb = 1e18;
    		}else if(k == 2)
    		{
    		    val.bb = v[p].second;
    		    val.rr = 1e18;
    		}
    		val.br = 1e18;
    		val.rb = 1e18;
    	}
        else{   
    	   	if (p <= m) l->upd(p, k);
    	    else r->upd(p, k);
    	    val.bb = min({
    	        l -> val.bb + r -> val.bb, 
    	        l -> val.br + r -> val.rb, 
    	        l -> val.br + r -> val.bb + price, 
    	        l -> val.bb + r -> val.rb + price
    	    });
    	    val.rb = min({
    	        l -> val.rb + r -> val.rb + price, 
    	        l -> val.rb + r -> val.bb, 
    	        l -> val.rr + r -> val.rb, 
    	        l -> val.rr + r -> val.bb + price});
    	    val.rr = min({
    	        l -> val.rr + r -> val.rr, 
    	        l -> val.rb + r -> val.br, 
    	        l -> val.rb + r -> val.rr + price, 
    	        l -> val.rr + r -> val.br + price});
    	    val.br = min({
    	        l -> val.bb + r -> val.br, 
    	        l -> val.bb + r -> val.rr + price, 
    	        l -> val.br + r -> val.br + price, 
    	        l -> val.br + r -> val.rr});
    	}
}

    Data qry(int a, int b)
    {
        if(a == s && b == e) return val;
        else if(b <= m) return l -> qry(a,b);
        else if(a > m) return r -> qry(a,b);
        else
        {
            Data d1 = l -> qry(a, m);
            Data d2 = r -> qry(m+1, b);
            Data ans;
            ans.bb = min({
                d1.bb + d2.bb, 
                d1.br + d2.rb, 
                d1.br + d2.bb + price, 
                d1.bb + d2.rb + price});
    	    ans.rb = min({
    	        d1.rb + d2.rb + price, 
        	    d1.rb + d2.bb,
        	    d1.rr + d2.rb,
        	    d1.rr + d2.bb + price});
    	    ans.rr = min({
    	        d1.rr + d2.rr, 
        	    d1.rb + d2.br, 
        	    d1.rb + d2.rr + price, 
        	    d1.rr + d2.br + price});
    	    ans.br = min({
    	        d1.bb + d2.br, 
    	        d1.bb + d2.rr + price, 
    	        d1.br + d2.br + price, 
    	        d1.br + d2.rr});
    	    return ans;
        }
    }
}*root;
signed main() {
	// your code goes here
    cin>>n>>q>>price;
    root = new node(0,n-1);
    for(int i = 0; i < n; i++)
    {
        cin>>v[i].first>>v[i].second;
    }
    for(int i = 0; i < n; i++)
    {
        cin>>c[i];
        root -> upd(i,c[i]);
    }
    for(int i = 0; i < q; i++)
    {
        int t,x,y;
        cin>>t>>x>>y;
        if(t == 1)
        {
            root -> upd(x,y);
        }else if(t == 2)
        {
            Data ans = root -> qry(x,y);
            cout<<min({ans.bb, ans.br, ans.rr, ans.rb})<<endl;
        }
    }
}
