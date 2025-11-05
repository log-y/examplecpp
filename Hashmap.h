/*
name: hashmap.h
date: 4/16/24
purpose: contains the function contracts and member variables for
the hashmap class. it includes the definition for the array and the
member functions that can alter it
*/

#ifndef HASHMAP_H
#define HASHMAP_H

#include <string>
#include <set>
#include <vector>

using namespace std;

class Hashmap{
public:
    
    Hashmap();
    void add(string word, int location);
    set<int> get(string word);

private:

    //struct will hold a word, and all its locations
    struct wordInfo {
        string word;
        set<int> locations;
    };
    
    void addHelper(int index, string word, int location);
    int findIndex(string word, int length);
    void rehash();
    void addWordInfo(wordInfo info, vector<vector<wordInfo>>& newMap);
    vector<vector<wordInfo>> map;
    int numElements;

    void printMap();
};

#endif