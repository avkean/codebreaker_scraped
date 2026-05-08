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
    vector < pair < int, int >> next_moves;
    long long current_row;
    long long current_column;
    bool target_found = false;
    bool available_moves = false;
    for (size_t a = 0; a < proccessing_moves.size(); a++)
    {
        current_row = proccessing_moves[a].first;
        current_column = proccessing_moves[a].second;
        if ((current_column - 1 >= 0)&&(current_column - 1 < column)&&(current_row < row)&&(current_row >= 0))
        {
            if ((characters[current_row][current_column - 1] != '#')&&(completed_moves[current_row][current_column - 1] == false))
            {
                next_moves.push_back(make_pair(current_row, current_column - 1));
                distance[current_row][current_column - 1] = next_distance;
                completed_moves[current_row][current_column - 1] = true;
                available_moves = true;
                if (characters[current_row][current_column - 1] == 'E')
                {
                    target_found = true;
                }
            }
            if ((characters[current_row][current_column - 1] == '#')&&(current_column - 2 >= 0)&&(current_column - 2 < column))
            {
                if ((completed_moves[current_row][current_column - 2] == false)&&(characters[current_row][current_column - 2] != '#'))
                {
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
        if ((current_column + 1 >= 0)&&(current_column + 1 < column)&&(current_row < row)&&(current_row >= 0))
        {
            if ((characters[current_row][current_column + 1] != '#')&&(completed_moves[current_row][current_column + 1] == false))
            {
                next_moves.push_back(make_pair(current_row, current_column + 1));
                distance[current_row][current_column + 1] = next_distance;
                completed_moves[current_row][current_column + 1] = true;
                available_moves = true;
                if (characters[current_row][current_column + 1] == 'E')
                {
                    target_found = true;
                }
            }
            if ((characters[current_row][current_column + 1] == '#')&&(current_column + 2 >= 0)&&(current_column + 2 < column))
            {
                if ((completed_moves[current_row][current_column + 2] == false)&&(characters[current_row][current_column + 2] != '#'))
                {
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
        if ((current_column >= 0)&&(current_column < column)&&(current_row + 1 < row)&&(current_row + 1 >= 0))
        {
            if ((characters[current_row + 1][current_column] != '#')&&(completed_moves[current_row + 1][current_column] == false))
            {
                next_moves.push_back(make_pair(current_row + 1, current_column));
                distance[current_row + 1][current_column] = next_distance;
                completed_moves[current_row + 1][current_column] = true;
                available_moves = true;
                if (characters[current_row + 1][current_column] == 'E')
                {
                    target_found = true;
                }
            }
            if ((characters[current_row + 1][current_column] == '#')&&(current_row + 2 >= 0)&&(current_row + 2 < row))
            {
                if ((completed_moves[current_row + 2][current_column] == false)&&(characters[current_row + 2][current_column] != '#'))
                {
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
        if ((current_column >= 0)&&(current_column < column)&&(current_row - 1 < row)&&(current_row - 1 >= 0))
        {
            if ((characters[current_row - 1][current_column] != '#')&&(completed_moves[current_row - 1][current_column] == false))
            {
                next_moves.push_back(make_pair(current_row - 1, current_column));
                distance[current_row - 1][current_column] = next_distance;
                completed_moves[current_row - 1][current_column] = true;
                available_moves = true;
                if (characters[current_row - 1][current_column] == 'E')
                {
                    target_found = true;
                }   
            }
            if ((characters[current_row - 1][current_column] == '#')&&(current_row - 2 >= 0)&&(current_row - 2 < row))
            {
                if ((completed_moves[current_row - 2][current_column] == false)&&(characters[current_row - 2][current_column] != '#'))
                {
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
    proccessing_moves.clear();
    proccessing_moves.insert(proccessing_moves.end(), next_moves.begin(), next_moves.end());
    next_moves.clear();
    if (target_found == true)
    {
        return 2;
    }
    else if (available_moves == true)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
int main(){
    int row;
    int column;
    cin >> row >> column;
    vector < vector< char>>characters(row , vector <char>(column));
    vector < vector < long long >> distance(row, vector <long long>(column));
    vector < pair <int , int>> proccessing_moves;
    vector < vector < bool >> completed_moves(row , vector <bool>(column, false));
    string Q;
    for (int i = 0; i < row; i++)
    {
        cin >> Q;
        for (int j = 0; j < column; j++)
        {
            characters[i][j] = Q[j];
            if (Q[j] == 'S')
            {
                distance[i][j] = 0;
                proccessing_moves.push_back(make_pair(i , j));
                completed_moves[i][j] = true;
            }
        }
    }
    long long next_distance = 0;
    int confirmation_completion = 1;
    do
    {
        next_distance++;
        confirmation_completion = breadth_first_search(characters, distance, proccessing_moves, completed_moves, next_distance, row , column);
    } while (confirmation_completion == 1);
    if (confirmation_completion == 0)
    {
        cout << "-1\n";
    }
    else
    {
        cout << next_distance << "\n";
    }
    
}