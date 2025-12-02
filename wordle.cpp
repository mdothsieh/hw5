#ifndef RECCHECK
// For debugging
#include <iostream>
// For std::remove
#include <algorithm> 
#include <map>
#include <set>
#endif

#include "wordle.h"
#include "dict-eng.h"
using namespace std;


// Add prototypes of helper functions here
void wordleHelper(const string& pattern, string& current, string floating,
const set<string>& dict, set<string>& results, int idx);

// Definition of primary wordle function
std::set<std::string> wordle(
    const std::string& in,
    const std::string& floating,
    const std::set<std::string>& dict)
{
    // Add your code here
    set<string> results;
    string current = in;
    wordleHelper(in, current,floating, dict,results,0);
    return results;

}
// Define any helper functions here
void wordleHelper(const string& pattern, string& current, string floating,
const set<string>& dict, set<string>& results, int idx)
{
    int n = pattern.size();
    // 3 case
    //Base case = if size is equal to n, all position fileld
    if(idx ==n){
        if(floating.empty()){ // floating used
            if (dict.find(current)!=dict.end()){ // word already exist in dictionary, and check if its real word
                results.insert(current);
            }
        }
        return;
    }

    int remaining = n - idx; // if floating is more than available then word is invalid
    if (static_cast<int>(floating.size())>remaining){
        return;
    }

    //case1: position is filled (green)
    if (pattern[idx] != '-'){ // if not - , a letter is in position
        char fixedLetter = pattern[idx];
        current[idx] = fixedLetter;

        //remove one copt of letter from floating
        for (int i = 0; i <static_cast<int>(floating.size()); i++){
            if(floating[i]==fixedLetter){
                floating.erase(i,1);
                break;
            }
        }

        //recursive call to next positionw
        wordleHelper(pattern, current, floating, dict, results, idx+1);
        return;
    }

    //case2: position not filled, has '-', test all letters
    bool floatingOnly = (static_cast<int>(floating.size()) == remaining); 
    for(char letter = 'a'; letter <='z'; letter++){ // try letter a to z in blank position
        if(floatingOnly){
            bool found = false;
            //check if letter in floating  
            for(int i =0; i<static_cast<int>(floating.size()); i++){
                if(floating[i]==letter){
                    found = true;
                    break;
                }
            }

            //if letter not in floating
            if(!found){
                continue;
            }
        }

        //copy floating 
        string updatedFloating = floating;
        //if letter is floating letter, remove one copy
        for(int i = 0; i < static_cast<int>(updatedFloating.size()); i++){
            if (updatedFloating[i]==letter){
                updatedFloating.erase(i,1);
                break;
            }
        }

        //put into current word
        current[idx]=letter;
        //recursive call
        wordleHelper(pattern,current,updatedFloating, dict, results, idx+1);

    }
}




