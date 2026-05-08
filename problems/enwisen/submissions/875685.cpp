#include "enwisen.h"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<long long>;

std::vector<int> finalStretch(ll mini,ll maxi,vector<int> ans)
{
    ans[mini]=0;
    ans[maxi]=ans.size()-1;
    for(int i=0;i<ans.size();i++)
    {
        if(ans[i]!=-1)
            continue;
        if(i==maxi || i==mini) continue;
        ans[i]=getMedianValue(mini,maxi,i);
    }
    return ans;
}

std::vector<int> recoverPermutation(int n) {
    //int a = getMedianValue(0, 1, 2);
    //int b = getLess(2, 3);
    vector<int> ans(n,-1);
    vll rupa({0,1,2,3});
    vll nina;
    vll momoka;
    //nina is min, momoka is max
    set<ll> minset({0,1,2,3});
    set<ll> maxset({0,1,2,3});
    vector<tuple<ll,ll,ll>> lastGuesses({
        make_tuple(1,2,3),
        make_tuple(0,2,3),
        make_tuple(0,1,3),
    });
    vll lastResponses;
    for(auto &[ichi,ni,san]:lastGuesses)
    {
        lastResponses.push_back(getMedianValue(ichi,ni,san));
    }
    for(int i=0;i<3;i++)
    {
        if(lastResponses[i]==(*min_element(lastResponses.begin(),lastResponses.end())))
        {
            momoka.push_back(rupa[i]);
        }
        else
        {
            nina.push_back(rupa[i]);
        }
    }
    ll lb=(*min_element(lastResponses.begin(),lastResponses.end()));
    ll ub=(*max_element(lastResponses.begin(),lastResponses.end()));
    if(momoka.size()<2)
        momoka.push_back(3);
    else
        nina.push_back(3);
    ll a=nina[0],b=nina[1],c=momoka[0],d=momoka[1];
    //cerr << lb << ',' << ub << '\n';
    for(ll i=4;i<n;i++)
    {
        
        ll e=i;
        ll res1=getMedianValue(b,e,c);
        ll res2;
        if(lb<res1 && res1<ub)
        {
            ans[e]=res1;
        }
        else if(res1<=lb)
        {
            res2=getMedianValue(a,b,e);
            if(res2<res1)
            {
                ans[b]=lb;
                b=e;
                lb=res2;
            }
            else
            {
                ans[a]=lb;
                a=e;
                lb=res1;
            }
        }
        else
        {
            res2=getMedianValue(c,d,e);
            if(res2>res1)
            {
                ans[c]=ub;
                c=e;
                ub=res2;
            }
            else
            {
                ans[d]=ub;
                d=e;
                ub=res1;
            }
        }
        //cerr << lb << ',' << ub << '\n';
    }
    ll minibasis;
    ll mini=-1;
    ll maxi=-1;
    if(getLess(a,b)==a)
    {
        mini=a;
        ans[b]=1;
    }
    else
    {
        mini=b;
        ans[a]=1;
    }
    if(getLess(c,d)==d)
    {
        maxi=c;
        ans[d]=n-2;
    }
    else
    {
        maxi=d;
        ans[c]=n-2;
    }
    ans[mini]=0;
    ans[maxi]=n-1;
    return ans;
}
