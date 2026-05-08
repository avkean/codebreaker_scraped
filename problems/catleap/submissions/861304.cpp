#include <iostream>
#include <cstring>
#include <algorithm>
#include <string.h>
#include <stdio.h>
#include <cmath>
#include <cctype>
#include <vector>
#include <utility>
#include <string_view>
#include <array>
#include <functional>
#include <map>
#include <tuple>
#include <string>
#include <queue>
using namespace std;
int breadth_first_search(vector<vector<char>> &characters, vector<vector<long long>> &distance, vector<pair < int , int>> &proccessing_moves, vector<vector<bool>> &completed_moves, long long &next_distance, int &row, int &column)
{
    // make an empty vector next_moves to replace the next set of position with proccessing_moves
    vector < pair < int, int >> next_moves;
    
    // initalize current_row and current_column as a convenient variable to look through the position of the proccessing_moves
    long long current_row;
    long long current_column;

    // target_found will check if a end position is found
    bool target_found = false;

    // available_moves will check if there is any available_moves that cat can move to
    bool available_moves = false;
    for (size_t a = 0; a < proccessing_moves.size(); a++)
    {
        current_row = proccessing_moves[a].first;
        current_column = proccessing_moves[a].second;
        
        // Check if there is available character when the cat move upwards by one space.
        if ((current_column - 1 >= 0)&&(current_column - 1 < column)&&(current_row < row)&&(current_row >= 0))
        {
            // Check if that available character is not '#' and not completed 
            if ((characters[current_row][current_column - 1] != '#')&&(completed_moves[current_row][current_column - 1] == false))
            {

                //Then, add that position to the next_moves and completed_moves, then, initalize its distance as next_distance variable
                next_moves.push_back(make_pair(current_row, current_column - 1));
                distance[current_row][current_column - 1] = next_distance;
                completed_moves[current_row][current_column - 1] = true;
                available_moves = true;
                if (characters[current_row][current_column - 1] == 'E')
                {
                    target_found = true;
                }
            }

            // If it is '#', then, check if there is an available character when the cat move upwards by two spaces.
            if ((characters[current_row][current_column - 1] == '#')&&(current_column - 2 >= 0)&&(current_column - 2 < column))
            {

                //Check if that available character is not completed and be '#'
                if ((completed_moves[current_row][current_column - 2] == false)&&(characters[current_row][current_column - 2] != '#'))
                {

                    //Then, add that position to the next_moves and completed_moves, then, initalize its distance as next_distance variable
                    next_moves.push_back(make_pair(current_row, current_column - 2));
                    distance[current_row][current_column - 2] = next_distance;
                    completed_moves[current_row][current_column - 2] = true;
                    available_moves = true;
                    if (characters[current_row][current_column - 2] == 'E')
                    {
                        target_found = true;
                    }
                }
            }
        }

        // Check if there is available character when the cat move downwards by one space.
        if ((current_column + 1 >= 0)&&(current_column + 1 < column)&&(current_row < row)&&(current_row >= 0))
        {

             // Check if that available character is not '#' and not completed
            if ((characters[current_row][current_column + 1] != '#')&&(completed_moves[current_row][current_column + 1] == false))
            {

                //Then, add that position to the next_moves and completed_moves, then, initalize its distance as next_distance variable
                next_moves.push_back(make_pair(current_row, current_column + 1));
                distance[current_row][current_column + 1] = next_distance;
                completed_moves[current_row][current_column + 1] = true;
                available_moves = true;
                if (characters[current_row][current_column + 1] == 'E')
                {
                    target_found = true;
                }
            }

            // If it is '#', then, check if there is an available character when the cat move downwards by two spaces.
            if ((characters[current_row][current_column + 1] == '#')&&(current_column + 2 >= 0)&&(current_column + 2 < column))
            {

                //Check if that available character is not completed and be '#'
                if ((completed_moves[current_row][current_column + 2] == false)&&(characters[current_row][current_column + 2] != '#'))
                {

                    //Then, add that position to the next_moves and completed_moves, then, initalize its distance as next_distance variable
                    next_moves.push_back(make_pair(current_row, current_column + 2));
                    distance[current_row][current_column + 2] = next_distance;
                    completed_moves[current_row][current_column + 2] = true;
                    available_moves = true;
                    if (characters[current_row][current_column + 2] == 'E')
                    {
                        target_found = true;
                    }
                }
            }
        }

        // Check if there is available character when the cat move to the right by one space.
        if ((current_column >= 0)&&(current_column < column)&&(current_row + 1 < row)&&(current_row + 1 >= 0))
        {

            // Check if that available character is not '#' and not completed
            if ((characters[current_row + 1][current_column] != '#')&&(completed_moves[current_row + 1][current_column] == false))
            {

                //Then, add that position to the next_moves and completed_moves, then, initalize its distance as next_distance variable
                next_moves.push_back(make_pair(current_row + 1, current_column));
                distance[current_row + 1][current_column] = next_distance;
                completed_moves[current_row + 1][current_column] = true;
                available_moves = true;
                if (characters[current_row + 1][current_column] == 'E')
                {
                    target_found = true;
                }
            }

            // If it is '#', then, check if there is an available character when the cat move to the right by two spaces.
            if ((characters[current_row + 1][current_column] == '#')&&(current_row + 2 >= 0)&&(current_row + 2 < row))
            {

                 //Check if that available character is not completed and be '#'
                if ((completed_moves[current_row + 2][current_column] == false)&&(characters[current_row + 2][current_column] != '#'))
                {

                    //Then, add that position to the next_moves and completed_moves, then, initalize its distance as next_distance variable
                    next_moves.push_back(make_pair(current_row + 2, current_column));
                    distance[current_row + 2][current_column] = next_distance;
                    completed_moves[current_row + 2][current_column] = true;
                    available_moves = true;
                    if (characters[current_row + 2][current_column] == 'E')
                    {
                        target_found = true;
                    }   
                }
            }
        }

        // Check if there is available character when the cat move to the left by one space.
        if ((current_column >= 0)&&(current_column < column)&&(current_row - 1 < row)&&(current_row - 1 >= 0))
        {

            // Check if that available character is not '#' and not completed
            if ((characters[current_row - 1][current_column] != '#')&&(completed_moves[current_row - 1][current_column] == false))
            {

                //Then, add that position to the next_moves and completed_moves, then, initalize its distance as next_distance variable
                next_moves.push_back(make_pair(current_row - 1, current_column));
                distance[current_row - 1][current_column] = next_distance;
                completed_moves[current_row - 1][current_column] = true;
                available_moves = true;
                if (characters[current_row - 1][current_column] == 'E')
                {
                    target_found = true;
                }   
            }

            // If it is '#', then, check if there is an available character when the cat move to the left by two spaces.
            if ((characters[current_row - 1][current_column] == '#')&&(current_row - 2 >= 0)&&(current_row - 2 < row))
            {

                //Check if that available character is not completed and be '#'
                if ((completed_moves[current_row - 2][current_column] == false)&&(characters[current_row - 2][current_column] != '#'))
                {

                    //Then, add that position to the next_moves and completed_moves, then, initalize its distance as next_distance variable
                    next_moves.push_back(make_pair(current_row - 2, current_column));
                    distance[current_row - 2][current_column] = next_distance;
                    completed_moves[current_row - 2][current_column] = true;
                    available_moves = true;
                    if (characters[current_row - 2][current_column] == 'E')
                    {
                        target_found = true;
                    }   
                }
            }
        }
    }
    
    // Replace the elements of vector proccessing_moves with vector of next_moves and clear next_moves 
    proccessing_moves.clear();
    proccessing_moves.insert(proccessing_moves.end(), next_moves.begin(), next_moves.end());
    next_moves.clear();

    // If end position is found, then, return 2.
    if (target_found == true)
    {
        return 2;
    }

    // If there are still available moves, then, return 1.
    else if (available_moves == true)
    {
        return 1;
    }

    // If there is no available moves and the end position is not found, then, return 0.
    else
    {
        return 0;
    }
}
int main(){
    int row;
    int column;
    // Get the max value of row and column
    cin >> row >> column;

    // initialize several vectors: characters to get the information of type of characters
    vector < vector< char>>characters(row , vector <char>(column));

    // distance to know the minimum distance required to get to a position 
    vector < vector < long long >> distance(row, vector <long long>(column));

    //proccessing_moves to know which position should we find available moves for the cat to move 
    vector < pair <int , int>> proccessing_moves;

    //completed_moves to know which position is already explored by the cat
    vector < vector < bool >> completed_moves(row , vector <bool>(column, false));

    // initialize all of the available characters
    string Q;
    for (int i = 0; i < row; i++)
    {
        cin >> Q;
        for (int j = 0; j < column; j++)
        {
            characters[i][j] = Q[j];
            // At the starting point, the distance is 0, initalize the proccessing_moves and completed_moves with starting position
            if (Q[j] == 'S')
            {
                distance[i][j] = 0;
                proccessing_moves.push_back(make_pair(i , j));
                completed_moves[i][j] = true;
            }
        }
    }
    // Use the next_distance variable to give value to the distance vector that will increase by 1 per loop.
    long long next_distance = 0;
    int confirmation_completion = 1;

    //Keep looping, until end position is found or no available moves
    do
    {
        next_distance++;
        confirmation_completion = breadth_first_search(characters, distance, proccessing_moves, completed_moves, next_distance, row , column);
    } while (confirmation_completion == 1);

    //If end position is not found, then, return -1
    if (confirmation_completion == 0)
    {
        cout << "-1\n";
    }

    // If end position is found, then, return the minimum time requied to get to that end position.
    else
    {
        cout << next_distance << "\n";
    }
    
}