/*
name: gerp.h
date: 4/16/24
purpose: contains the function contracts and member variables for
the gerp class. the gerp class will bring together the hashmap and 
the storage/indexing of the files so we can easily query words to 
find their locations
*/

#include <vector>
#include <string>
#include <set>
#include <iostream>
#include <fstream>
#include "Hashmap.h"
#include "DirNode.h"
#include "FSTree.h"

#ifndef GERP_H
#define GERP_H


using namespace std;

class Gerp
{
public:

    Gerp(string directoryName, string outputfile);

private:

    void indexFiles(string filename);
    void commandLoop(string directoryName, string outputfile);

    void uppercaseSearch(string word, ofstream& outputFile);
    void lowercaseSearch(string word, ofstream& outputFile);

    void toLowercase(string& word);

    string stripNonAlphaNum(string input);
    bool isAlphaNumeric(char c);
    void indexHelper(DirNode* curr, string path);
    void processFile(string filename);

    vector<string> lines; //maps an integer index to a line in the file list
    Hashmap uppercase; //holds the hashmap for an uppercase search
    Hashmap lowercase; //holds the hashmap for a lowercase search

};

#endif