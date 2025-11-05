/*
name: hashmap.cpp
date: 4/22/24
purpose: contains the implementation for the functions that will
add and get data from the map. this shows how we interact with our
vectors and how we resize and rehash.
*/

#include <string>
#include <vector>
#include <iostream>
#include <functional>
#include <set>

#include "Hashmap.h"

using namespace std;

/*
name: hashmap()
input: none
output: none
purpose: initializes the map by adding many empty rows
effect: adds 101 empty rows into map
*/
Hashmap::Hashmap()
{
    numElements = 0; // size represents number of elements in hashmap
    map.resize(101); 
    // to prevent early collisions/unecessary expanding, set the initial size to
    // 101. also makes it easier to handle the 70-75% load factor rule
}

/*
name: add
input: a word to be hashed and put into the data structure, and an int location
representing where in the file structure it appears
output: nothing
purpose: adds a key-value pair to the hashmap
effect: updates the map with a new location of a word
*/
void Hashmap::add(string word, int location){
    if (numElements > 0.75 * map.size()){ //optimize load factor
        rehash();
    }

    if(word == ""){ //edge case where you try to add an invalid word
        return;
    }

    int index = findIndex(word, map.size());

    // if the bucket is empty
    if (map[index].size() == 0){
        addHelper(index, word, location);
        return;
    }

    // if you want to add a location to a word that's already in map
    for (int i = 0; i < map[index].size(); i++){
        if (word == map[index][i].word){
            map[index][i].locations.insert(location);
            return;
        }
    }

    // if a word isn't in the bucket already
    addHelper(index, word, location);
}

/*
name: addHelper
input: int index representing the bucket in map to add to, string word and int
location representing a word and a location it appears in
output: void
purpose: creates a struct based on word and location and adds it to the map
effect: adds the appropriate wordInfo struct to map
*/
void Hashmap::addHelper(int index, string word, int location){
    wordInfo newWordInfo; //create a new struct
    newWordInfo.word = word; //fill in the word
    newWordInfo.locations.insert(location); //add a new location
    map[index].push_back(newWordInfo); //add it to the chain
}

/*
name: get
input: a word
output: a set representing the locations where that word appears in the
file structure
purpose: returns the locations where a particular word appears
effect: none
*/
set<int> Hashmap::get(string word){
    int index = findIndex(word, map.size()); 

    //search through the bucket to see if the word is in there
    for(int i = 0; i < map[index].size(); i++){
        if(map[index][i].word == word){
            return map[index][i].locations;
        }
    }

    //if the word isn't in there, return an empty set
    set<int> emptySet;
    return emptySet;
}

/*
name: rehash
input: none
output: none
purpose: rehashes the data table when there are too many elements
effect: expands the map and fills it with previous data
*/
void Hashmap::rehash(){
    //expand size of new hashTable by x2+1
    int newMapSize = map.size() * 2 + 1;
    vector<vector<wordInfo>> newMap(newMapSize);

    //iterate through old map, and relocate the wordInfo
    for (int i = 0; i < map.size(); i++){
        for (int k = 0; k < map[i].size(); k++){
            addWordInfo(map[i][k], newMap);
        }
    }

    //redirect the map
    map = newMap;
}

/*
name: addWordInfo
input: a wordInfo struct representing the information to be rehashed, a
vector<vector<wordInfo>> representing the new hashmap that it will be hashed
into
output: void
purpose: takes in a wordInfo struct and places it in a new hashmap
effect: adds the wordInfo to newMap
*/
void Hashmap::addWordInfo(wordInfo info, vector<vector<wordInfo>> &newMap){
    int index = findIndex(info.word, newMap.size()); //find the right chain
    newMap[index].push_back(info); //add it to the end of chain
}

/*
name: findIndex
input: a string word that will be turned into an index in a map
output: an int representing its index in an array/vector
purpose: takes a word and finds its index in a vector of size 'length'
effect: none
*/
int Hashmap::findIndex(string word, int length){
   int hashNumber = hash<string>{}(word); //get the hash
   if(hashNumber <= 0){ //turn the hash positive
        hashNumber = hashNumber * -1;
   }
   return hashNumber % length; //% will find its index in the map
}

/*
USED ONLY IN TESTING
name: printmap
input: nothing
output: void
purpose: prints map to terminal
effect: none
*/
void Hashmap::printMap(){
    for(int i = 0; i < map.size(); i++){
        cout << "Line: " << i << " ( ";
        for(int j = 0; j < map[i].size(); j++){
            cout << map[i][j].word << " {";
            for(int elem : map[i][j].locations){
                cout << elem << ",";
            }
            cout << "} ";
        }
        cout << " )" << endl;
    }
}