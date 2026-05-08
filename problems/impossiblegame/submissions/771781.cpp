#include "impossiblegame.h"
#include <bits/stdc++.h>

std::vector<std::string> solve(int T) {
    std::vector<std::string> ans;
    if (T == 0) ans.push_back("Tidal Wave");
    else if (T == 1) ans.push_back("SAVE AS");
    else if (T == 2) ans.push_back("Flurry");
    else if (T == 3) ans.push_back("Deadlocked");
    else if (T == 4) ans.push_back("Conical Depression");
    else if (T == 5) ans.push_back("Devil Vortex");
    else if (T == 6) ans.push_back("Invisible Deadlocked");
    else if (T == 7) ans.push_back("MikuMikuMikuMiku");
	else if (T == 8) ans.push_back("SlaughterHouse");
    else if (T == 9) ans.push_back("I wanna be kocmoc");
    else if (T == 10) ans.push_back("Place");
    else if (T == 11) ans.push_back("Nhelv");
	
	else if (T == 12) ans.push_back("Finding love");
	else if (T == 13) ans.push_back("An Yujin");
	else if (T == 14) {ans.push_back("UltraSonic");ans.push_back("HyperSonic");ans.push_back("SubSonic");}
    else if (T == 15) ans.push_back("Element 111 Rg");
	else if (T == 16) ans.push_back("auto play area");
    else if (T == 17) ans.push_back("Zodiac");
    else if (T == 18) ans.push_back("Jawbreaker");
    else if (T == 19) ans.push_back("Denouement");
else if(T==20) ans.push_back("Io");
	else if (T == 21) ans.push_back("math");
	else if (T == 22) ans.push_back("no jokes");
	else if (T == 23) ans.push_back("Cry About It");
	else if (T == 24) ans.push_back("xGARDENx");
	else if (T == 25) ans.push_back("Ascension To Heaven");
	else if (T == 26) {ans.push_back("Blade of Justice"); ans.push_back("Electroman Adventures");}
    else if (T == 27) {ans.push_back("hi"); ans.push_back("Theory of Everything");}
	else if (T == 28) ans.push_back("Despicable XX");
    else if (T == 29) ans.push_back("Bass Cave");
	else if (T == 30) ans.push_back("Otu");
    return ans;
}