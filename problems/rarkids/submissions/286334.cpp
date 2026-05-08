#include "rarkids.h"
#include <bits/stdc++.h>

//Subtask 1: Sorting (in descending order)
int subtask1(std::vector<std::vector<int> > grid) { //grid is 3x3
    if(grid[1][0] == 0 && grid[1][1] == 1) return 0;
    if(grid[1][1] == 0 && grid[1][2] == 1) return 1;
    return grid[1][1];
}

//Subtask 2: Unary addition of multiple numbers
int subtask2(std::vector<std::vector<int> > grid) { //grid is 3x3
    if(grid[1][0] == 0 && grid[1][1] == 1) return 0;
    if(grid[1][1] == 0 && grid[1][2] == 1) return 1;
    if(grid[1][1] == 0 && grid[2][1] == 1 && grid[1][0] != 2 && grid[2][0] == 1) return 1;
    if(grid[1][1] == 1 && grid[0][1] == 0 && grid[0][2] != 1 && grid[1][0] != 2) return 0;
    return grid[1][1];
}

//Subtask 3: Binary subtraction of two numbers
int subtask3(std::vector<std::vector<int> > grid) { //grid is 3x3
    if(grid[1][0] == 1 && grid[1][1] == 1) return 0;
    if(grid[1][1] == 1 && grid[1][2] == 1) return 0;
    if(grid[1][0] == 2){
       if(grid[1][2] == 1){
            if(grid[0][2] != 0) return grid[1][1];
            if(grid[0][2] == 0) return 1;
       }
       else if(grid[1][2] == 0){
            if(grid[2][2] != 1) return grid[1][1];
            if(grid[2][2] == 1 && grid[2][1] == 1) return grid[1][1];
            if(grid[2][2] == 1 && grid[1][1] == 1) return 0;
            if(grid[2][2] == 1 && grid[1][1] == 0) return 0;
       }
    }
    else{
        if(grid[1][1] == 1){
            if(grid[0][1] != 0) return grid[1][1];
            if(grid[0][1] == 0) return 0;
       }
       else if(grid[1][1] == 0){
            if(grid[2][1] != 1) return grid[1][1];
            if(grid[2][0] == 1 && grid[2][1] == 1) return grid[1][1];
            if(grid[2][1] == 1 && grid[1][0] == 1) return 0;
            if(grid[2][1] == 1 && grid[1][0] == 0) return 1;
       }
    }


	return 0;
}

//Subtask 4: Binary addition of multiple numbers
int subtask4(std::vector<std::vector<int> > grid) { //grid is 3x5
    if(grid[1][3] == 1 && grid[1][2] == 0) return 1;
    if(grid[2][0] == 2 && grid[2][1] == 1 && grid[2][2] == 1 && grid[1][1] == 0 && grid[1][2] == 1 && grid[1][3] != 1) return 1;
    if(grid[1][2] == 1 && grid[1][1] == 0) return 0;
    /*
          0 3
      3 1 1

    */
    if(grid[1][1] == 2 && grid[1][2] == 1 && grid[1][3] == 1 && grid[0][3] == 0 && grid[0][4] != 1) return 0;
    /*
        0 3
    3 1 1

    */
    if(grid[1][0] == 2 && grid[1][1] == 1 && grid[1][2] == 1 && grid[0][2] == 0 && grid[0][3] != 1) return 0;
    if(grid[2][0] == 2 && grid[2][1] == 1 && grid[2][2] == 1 && grid[1][2] == 0 && grid[1][3] != 1) return 1;

    /*
        0 1 3
      3 1 1

    */
    if(grid[1][1] == 2 && grid[1][2] == 1 && grid[1][3] == 1 && grid[0][2] == 0 && grid[0][3] == 1 && grid[0][4] != 1) return 0;
    /*
      0 1 3
    3 1 1

    */
    if(grid[1][0] == 2 && grid[1][1] == 1 && grid[1][2] == 1 && grid[0][1] == 0 && grid[0][2] == 1 && grid[0][3] != 1) return 0;
	return grid[1][2];
}
int dx[4] = {0, 0, 1, -1}, dy[4] = {1, -1, 0, 0};

//Subtask 5: Maze
int subtask5(std::vector<std::vector<int> > grid) { //grid is 3x3
	if(grid[1][1] == 0 && ((grid[0][1] == 2 || grid[0][1] == 1) + (grid[1][0] == 2 || grid[1][0] == 1) + (grid[1][2] == 2 || grid[1][2] == 1) + (grid[2][1] == 2 || grid[2][1] == 1)) >= 3 ) return 1;
    return grid[1][1];
}
