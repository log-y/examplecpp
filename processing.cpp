/*
name: processing.cpp
date: 4/15/24
purpose: the purpose of this cpp file is to contain the code implementation
for stripNonAlphaNum and traverseDirectory.
*/

#include "DirNode.h"
#include "FSTree.h"
#include "processing.h"

#include <iostream>
#include <string>

using namespace std;

/*
name: stripNonAlphaNum
input: string input representing the word you want to strip
output: the input string without trailing non-alpha-numeric chars
purpose: strips the trailing non-alpha-numeric chars from beginning
and end of input string
effect: none
*/
string stripNonAlphaNum(string input){
    int start = 0;
    int end = input.length();

    // find the index of the first alphanumeric char
    int i = 0;
    while (i < end and not isAlphaNumeric(input[i])) {
        i++;
    }
    start = i;

    // find the index of the last alphanumeric char
    i = input.length() - 1;
    while (i >= start and not isAlphaNumeric(input[i])) {
        i--;
    }
    end = i;
    
    // make a substring from the first to last alphanum char
    if((start == 0) and (end == (int)input.length())){ //catches invalid strings
        return "";
    }
    else{
        return input.substr(start, end - start + 1);
    }
}

/*
name: isAlphaNumeric
input: char c
output: boolean representing if c is alphanumeric
purpose: determines if a char is alphanumeric
effect: none
*/
bool isAlphaNumeric(char c){
    return (c >= 48 and c <= 57) or (c >= 65 and c <= 90) 
        or (c >= 97 and c <= 122);
}

/*
name: traverseDirectory
input: string directory representing the name of a directory
output: void
purpose: prints the names of all the files under the directory
effect: none
*/
void traverseDirectory(string directory){
    FSTree tree(directory);
    DirNode* root = tree.getRoot();
    std::string path = "";
    traverseHelper(root, path);
}

/*
name: traverseHelper
input: FSTree root, representing the root of the directory n-ary tree,
and a string path, representing the path of each file to be printed
output: void
purpose: prints the name of all the files under the directory root
effect: none
*/
void traverseHelper(DirNode* curr, string path){
    path += curr->getName();
    if (curr->isEmpty()){ //if empty directory, do nothing
    }   
    if(curr->hasSubDir()){ //if has subdirectory, traverse subdirectories
        for (int i = 0; i < curr->numSubDirs(); i++){
            DirNode *next = curr->getSubDir(i);
            traverseHelper(next, path + "/");
        }
    }
    if(curr->hasFiles()){ //if has files, print the filenames
        for (int i = 0; i < curr->numFiles(); i++)
            cout << path << "/" << curr->getFile(i) << endl;
    }
}
