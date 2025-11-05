/*
name: unit_tests.h
date: 4/10/24
purpose: test accuracy of various functions we code.
tests normal cases and edge cases.
*/

#include "processing.h"
#include "DirNode.h"
#include "FSTree.h"
#include "Hashmap.h"

#include <iostream>
#include <cassert>
#include <stdexcept>
#include <string>
#include <set>

using namespace std;

// tests if isAlphaNumeric is working on the 
// edges and middle of alphanumeric bounds
void alphaNumTestCorrect(){
    char c = 'A';
    assert(isAlphaNumeric(c));
    c = 'Z';
    assert(isAlphaNumeric(c));
    c = 'a';
    assert(isAlphaNumeric(c));
    c = 'b';
    assert(isAlphaNumeric(c));
    c = '0';
    assert(isAlphaNumeric(c));
    c = '9';
    assert(isAlphaNumeric(c));
    c = 'm';
    assert(isAlphaNumeric(c));
    c = 'M';
    assert(isAlphaNumeric(c));
    c = '5';
    assert(isAlphaNumeric(c));
}

// tests if isAlphaNumeric throws false on chars outside of alphanumeric bounds
void alphaNumTestIncorrect(){
    char c = '{';
    assert(not isAlphaNumeric(c));
    c = '}';
    assert(not isAlphaNumeric(c));
    c = '-';
    assert(not isAlphaNumeric(c));
    c = '=';
    assert(not isAlphaNumeric(c));
    c = '+';
    assert(not isAlphaNumeric(c));
    c = '_';
    assert(not isAlphaNumeric(c));
    c = '"';
    assert(not isAlphaNumeric(c));
    c = '/';
    assert(not isAlphaNumeric(c));
    c = '.';
    assert(not isAlphaNumeric(c));
    c = ',';
    assert(not isAlphaNumeric(c));
}

//tests stripNonAlpha on case with no non-alpha-num

void stripNonAlphaNumTest(){
    string s = stripNonAlphaNum("test");
    assert(s == "test");
}

// tests stripNonAlpha on case with empty string
void stripNonAlphaNumTest4(){
    string s = stripNonAlphaNum("");
    cout << s;
    assert(s == "");
}

//tests stripNonAlpha on case with non-alpha-num at end
void stripNonAlphaNumTest1(){
    string s = stripNonAlphaNum("asdf!@#");
    assert(s == "asdf");
}

//tests stripNonAlpha on case with non-alpha-num at front
void stripNonAlphaNumTest2(){
    string s = stripNonAlphaNum("!@#here");
    assert(s == "here");
}

// tests stripNonAlpha on case with non-alpha-num on both ends
void stripNonAlphaNumTest3(){
    string s = stripNonAlphaNum("!@#test!@#");
    assert(s == "test");
}

// tests stripNonAlpha on case with invalid string
void stripNonAlphaNumTest5(){
    string s = stripNonAlphaNum("!@#!@#");
    assert(s == "");
}

// tests a case given in the spec
void stripNonAlphaNumTest6(){
    string s = stripNonAlphaNum("comp&!$15");
    assert(s == "comp&!$15");
}

// tests a case of non-alpha char in the middle of a word
void stripNonAlphaNumTest7(){
    string s = stripNonAlphaNum("!@comp-15&!$");
    assert(s == "comp-15");
}

// tests all the examples in the spec
void stripNonAlphaTest8(){
    string s = stripNonAlphaNum("comp");
    assert(s == "comp");
    s = stripNonAlphaNum("comp.");
    assert(s == "comp");
    s = stripNonAlphaNum("-comp");
    assert(s == "comp");
    s = stripNonAlphaNum("&&comp");
    assert(s == "comp");
    s = stripNonAlphaNum("comp?!");
    assert(s == "comp");
    s = stripNonAlphaNum("@#comp?@!");
    assert(s == "comp");
}

// tests traverse on large tree

void traverseTest(){
    traverseDirectory("largeGutenberg");
}


// tests traverse on entire test directory
void traverseTest1(){
    traverseDirectory("proj-gerp-test-dirs");
}

// tests traverse on medium Gutenberg
void traverseTest2(){
    traverseDirectory("proj-gerp-test-dirs/mediumGutenberg");
}

// tests traverse on tinyData
void traverseTest4(){
    traverseDirectory("proj-gerp-test-dirs/tinyData");
}

// tests traverse on small Gutenberg
void traverseTest3(){
    traverseDirectory("proj-gerp-test-dirs/smallGutenberg");
}

// tests traverse on specifically empty directories
void traverseTest4(){
    traverseDirectory("emptyDirectory");
}


//-------------------- TESTS FOR OUR HASHMAP --------------------

void hashmaptest(){
    Hashmap map;
}


//tests adding to the same chain, with rehashing
void hashtest1(){
    Hashmap map;
    map.add("cat", 3);
    map.add("cat", 4);
    map.add("cat", 5);
    map.add("cat", 6);
    map.add("cat", 3);
    map.printMap();
}

//tests hashing
//i couldn't really assert anything, so i just checked terminal to
//see if they were giving me random big numbers
void testhashing(){
    Hashmap map;
    map.findIndex("cat", 2);
    map.findIndex("kitty", 2);
    map.findIndex("meow", 2);
    map.findIndex("paw", 2);
}


//tests adding to the same chain, then printing
void hashmaptest2(){
    Hashmap map;
    map.add("cat", 3);
    map.add("cat", 4);
    map.add("cat", 5);
    map.add("cat", 6);
    map.add("cat", 3);
    map.printMap();
}

//tests adding to different chains, then printing
void hashmaptest5(){
    Hashmap map;
    map.add("cat", 3);
    map.add("paw", 4);
    map.add("meow", 5);
    map.add("dog", 6);
    map.add("bark", 3);
    map.add("here", 3);
    map.add("there", 3);
    map.add("her1e", 3);
    map.add("her4e", 3);
    map.add("he5re", 3);
    map.add("her6e", 3);
    map.printMap();
}

//tests adding to different chains, with repeats, then printing
void hashmaptest3(){
    Hashmap map;
    map.add("cat", 3);
    map.add("paw", 4);
    map.add("meow", 5);
    map.add("dog", 6);
    map.add("bark", 3);
    map.add("here", 3);
    map.add("there", 3);
    map.add("her1e", 3);
    map.add("her4e", 3);
    map.add("he5re", 3);
    map.add("her6e", 3);
    map.add("cat", 4);
    map.add("cat", 5);
    map.add("cat", 6);
    map.add("cat", 4);
    map.printMap();
}

//tests getting a set
void hashmaptest4(){
    Hashmap map;
    map.add("cat", 3);
    map.add("paw", 4);
    map.add("meow", 5);
    map.add("dog", 6);
    map.add("bark", 3);
    map.add("here", 3);
    map.add("there", 3);
    map.add("her1e", 3);
    map.add("her4e", 3);
    map.add("he5re", 3);
    map.add("her6e", 3);
    map.add("cat", 4);
    map.add("cat", 5);
    map.add("cat", 6);
    map.add("cat", 6);
    set<int> catset = map.get("cat");
    for(int elem : catset){
        cout << elem << ",";
    }
}


