/*
name: processing.h
date: 4/10/24
purpose: contains the definitions for the functions required in phaseOne,
stripNonAlphaNum and traverseDirectory
*/

#ifndef __PROCESSING_H
#define __PROCESSING_H

#include <string>
#include "DirNode.h"

using namespace std;

string stripNonAlphaNum(string input);
void traverseDirectory(string directory);
bool isAlphaNumeric(char c);
void traverseHelper(DirNode* curr, string path);

#endif 