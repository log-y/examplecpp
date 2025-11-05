/*
name: main.cpp
date: 4/23/2024
purpose: checks for a valid input, then constructs a gerp object. 
the gerp object is indexes the files, then opens a command loop
for users to query.
*/

#include <string>
#include <iostream>

#include "Gerp.h"

using namespace std;

bool compare(const char* str1, const char* str2);

/*
name: main
input: int argv representing number of elements, char* argc representing
filenames:
output: int representing whether the program finished successfully or not
purpose: command loop for getting in queries from the user
effect: writes locations to the file(s) specified in command line
*/
int main(int argv, char* argc[]){
    if(not (argv == 3 and (compare(argc[0], "./gerp")))){
        cerr << "Usage: ./gerp inputDirectory outputFile" << endl;
        exit(EXIT_FAILURE);
    }
    Gerp gerp(argc[1], argc[2]);
}

/*
name: compareString()
input: two pointers to chars*
output: boolean representing whether the strings are equal
purpose: sees if two strings are equal
effects: none
*/
bool compare(const char* str1, const char* str2) {
    while (*str1 != '\0' and *str2 != '\0') { //goes through each string
        if (*str1 != *str2) { //if there's a difference
            return false;
        }
        ++str1;
        ++str2;
    }
    return *str1 == '\0' and *str2 == '\0'; //in case of different lengths
}