#include <bits/stdc++.h>
#include "bob.h"
using namespace std;
using namespace chrono;

namespace sendbobs {

    std::chrono::_V2::system_clock::time_point start, stop;
    int bobs = 0;
    int alices = 0;
    int bobanswer = 0;

}

using namespace sendbobs;


void initBob(int N, std::vector<std::pair<int,int>> V, int B){

    bobanswer = B;

    start = high_resolution_clock::now();

}
int bob(int M, std::pair<int,int> &guess){

    stop = high_resolution_clock::now();

    bobs += 4;
    alices += 4;

    // check if alice has answered
    int duration = duration_cast<milliseconds>(stop - start).count();

    if (duration >= 400) {
        guess = {alices - 3, bobanswer};
    } else if (duration >= 300) {
        guess = {alices - 2, bobanswer};
    } else if (duration >= 200) {
        guess = {alices - 1, bobanswer};
    } else if (duration >= 100) {
        guess = {alices, bobanswer};
    } 

    // answer if self

    while (bobs >= bobanswer) {
        this_thread::sleep_for(std::chrono::milliseconds(100));
        bobs--;
    }

    start = high_resolution_clock::now();

    return 0;
}
