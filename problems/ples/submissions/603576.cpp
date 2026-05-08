#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    
    vector<int> boysWantTaller, boysWantShorter;
    vector<int> girlsWantTaller, girlsWantShorter;

    
    for (int i = 0; i < N; ++i) {
        int h;
        cin >> h;			// taking in height and stuff
        if (h > 0) boysWantTaller.push_back(h);
        else boysWantShorter.push_back(-h);
    }

   
    for (int i = 0; i < N; ++i) {
        int h;
        cin >> h;       // take in more heights and stuff
        if (h > 0) girlsWantTaller.push_back(h);
        else girlsWantShorter.push_back(-h);
    }

    // Sort groups
    sort(boysWantTaller.begin(), boysWantTaller.end());
    sort(boysWantShorter.begin(), boysWantShorter.end());
    sort(girlsWantTaller.begin(), girlsWantTaller.end());
    sort(girlsWantShorter.begin(), girlsWantShorter.end());

    int pairs = 0;

   // match the short men w tall women
    int i = 0, j = 0;
    while (i < boysWantTaller.size() && j < girlsWantShorter.size()) {
        if (boysWantTaller[i] < girlsWantShorter[j]) {
            ++pairs;
            ++i;
            ++j;
        } else {
            ++j;
        }
    }

    // match shorter girls w men
    i = 0, j = 0;
    while (i < boysWantShorter.size() && j < girlsWantTaller.size()) {
        if (boysWantShorter[i] > girlsWantTaller[j]) {
            ++pairs;
            ++i;
            ++j;
        } else {
            ++i;
        }
    }

    cout << pairs << '\n';
    return 0;
}
