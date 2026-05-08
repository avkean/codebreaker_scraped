#include <bits/stdc++.h>
#include "enwisen.h"
#include <vector>

using namespace std;
using ll = long long;

vector<int> recoverPermutation(int N) {
    
    vector<int> P(N, -1);
    
    // establish medResults first
    vector<ll> indices = {0, 1, 2, 3};
    vector<ll> medResult(4);
    
    medResult[0] = getMedianValue(indices[1], indices[2], indices[3]);
    medResult[1] = getMedianValue(indices[2], indices[3], indices[0]);
    medResult[2] = getMedianValue(indices[3], indices[0], indices[1]);

    if (medResult[0] == medResult[1]) {
        medResult[3] = medResult[2];
    } else if (medResult[0] == medResult[2]) {
        medResult[3] = medResult[1];
    } else {
        medResult[3] = medResult[0];
    }

    sort(indices.begin(), indices.end(), [&] (const ll a, ll b) {
        return medResult[a] < medResult[b];
    });
    sort(medResult.begin(), medResult.end());

    ll lb = medResult[0], ub = medResult[2];

    for (ll i = 4; i < N; i++) {

        ll nextInd = i;
        ll res1 = getMedianValue(indices[1], indices[3], nextInd);
        
        if (lb < res1 && res1 < ub) {  // nextInd is the median
            P[nextInd] = res1;
            continue;
        } else if (res1 <= lb) {  // test two running mins
            ll res2 = getMedianValue(indices[2], indices[3], nextInd);
            if (res2 != res1) {  // chose lb correctly
                P[indices[3]] = lb;
                indices[3] = nextInd;
                lb = res2;
            } else { // the other one is lb
                P[indices[2]] = lb;
                indices[2] = nextInd;
                lb = res1;
            }
        } else { // test two running maxes
            ll res2 = getMedianValue(indices[0], indices[1], nextInd);
            if (res2 != res1) {  // chose ub correctly
                P[indices[1]] = ub;
                indices[1] = nextInd;
                ub = res2;
            } else { // the other one is ub
                P[indices[0]] = ub;
                indices[0] = nextInd;
                ub = res1;
            }
        }

    }

    set<ll> remainingNumbers;
    for (ll v = 0; v < N; v++) {
        remainingNumbers.insert(v);
    }
    for (ll i = 0; i < N; i++) {
        if (P[i] != -1) remainingNumbers.erase(P[i]);
    }

    vector<ll> remVals;
    for (ll x : remainingNumbers) remVals.push_back(x);

    ll globalMin = remVals[0];
    ll secondMin = remVals[1];
    ll secondMax = remVals[2];
    ll globalMax = remVals[3];

    ll lowA = indices[2], lowB = indices[3];
    ll highA = indices[0], highB = indices[1];

    ll lowSmaller = getLess(lowA, lowB);
    ll lowLarger = (lowA == lowSmaller ? lowB : lowA);
    P[lowSmaller] = globalMin;
    P[lowLarger] = secondMin;

    ll highSmaller = getLess(highA, highB);
    ll highLarger = (highA == highSmaller ? highB : highA);
    P[highSmaller] = secondMax;
    P[highLarger] = globalMax;

    return P;

}