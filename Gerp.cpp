/*
name: gerp.cpp
date: 4/23/2024
purpose: contains the implementation for the gerp class.
this will show how we read in the files, stored lines in our data structure,
and queried our hashmaps for the locations of specific words
*/

#include <vector>
#include <string>
#include <set>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

#include "Gerp.h"
#include "Hashmap.h"

using namespace std;

/*
name: gerp
input: a string representing the directory to index, an outputfile that
represents the name of the outputFile to write to
output: none
purpose: indexes the files and opens the command loop
index: writes result to an outputFile
*/
Gerp::Gerp(string directoryName, string outputFile){
    try{
        indexFiles(directoryName); //checks if you opened a valid directory
    }
    catch(const std::runtime_error &e){
        cerr << "Could not build index, reason:" << endl;
        cerr << "Directory \"" << directoryName 
        << "\" not found: could not build tree" << endl;
        return;
    }
    commandLoop(directoryName, outputFile);
}

/*
name: commandLoop
input: a string that represents the name of an outputfile to write to
output: void
purpose: takes in queries from the user and runs the appropriate command to 
write it into the outputfile
effect: writes answers to the queries into a file outputFile
*/
void Gerp::commandLoop(string directoryName, string outputfile){
    ofstream output(outputfile);
    cout << "Query? ";
    string input = "";
    while((input != "@quit" and input != "@q") and cin >> input){ //take a line
        stringstream ss(input);
        string command = "";
        while(ss >> command){ 
            if(command == "@f"){
                string newOutputName = "";
                cin >> newOutputName; //grab the name of the new output file
                if(newOutputName == directoryName){ //checks an edge case
                    cout << "Could not open " << directoryName << endl;
                    return;
                }
                output.close(); //close previous
                output.open(newOutputName); //open again
                cout << "Query? ";
            }
            else if(command == "@q" or command == "@quit"){
                input = "@q"; //if the quit was found within a line
            }
            else if (input == "@i" or input == "@insensitive"){
                cin >> command; //grabs the next word to run lowercase 
                command = stripNonAlphaNum(command);
                lowercaseSearch(command, output);
                cout << "Query? ";
            }
            else{
                command = stripNonAlphaNum(command);
                uppercaseSearch(command, output);
                cout << "Query? ";
            }
        } 
    }
    output.close();
    cout << "Goodbye! Thank you and have a nice day." << endl;
}

/*
name: uppercaseSearch
input: string word representing the word to be search, ofstream& outputFile
representing the outputFile to write to 
output: void
purpose: searches for all lines in the directory where string word appears, 
then writes the lines to outputFile. this is a case sensitive search.
effect: lines are written into outputFile
*/
void Gerp::uppercaseSearch(string word, ofstream& output){
    set<int> locations = uppercase.get(word); //find the locations
    if(locations.size() == 0){ //if there are no locations
        output << word << " Not Found. Try with @insensitive or @i." << endl;
    }
    else{
        for(int i : locations){ //if there ARE locations
            output << lines[i] << endl; //print all the locations into output
        }
    }
}

/*
name: uppercaseSearch
input: string word representing the word to be search, ofstream& outputFile
representing the outputFile to write to
output: void
purpose: searches for all lines in the directory where string word appears, 
then writes the lines to outputFile. this is a case insensitive search.
effect: lines are written into outputFile
*/
void Gerp::lowercaseSearch(string word, ofstream& output){
    string oldWord = word;
    toLowercase(word);
    set<int> locations = lowercase.get(word); //find the locations
    if(locations.size() == 0){ //if there are no locations
        output << oldWord << " Not Found." << endl;
    }
    else{
        for(int i : locations){ //if there ARE locations
            output << lines[i] << endl; //print all the locations into output
        }
    }
}

/*
name: indexFiles
input: string representing the name of the directory to be indexed
output: void
purpose: goes through the directory and indexes each file by adding each line
in the file to a vector
effect: adds all lines to  vector<string> lines 
*/
void Gerp::indexFiles(string filename){
    FSTree tree(filename);
    DirNode* root = tree.getRoot(); 
    string path = ""; //will keep track of current path
    indexHelper(root, path);
}

/*
name: indexHelper
input: DirNode* curr, representing the root of the directory n-ary tree,
and a string path, representing the path of each file to be printed
output: void
purpose: index all the files under the directory specified in indexFiles
effect: none
*/
void Gerp::indexHelper(DirNode* curr, string path){
    path += curr->getName();
    if (curr->isEmpty()){ //if empty directory, do nothing
    }   
    if(curr->hasSubDir()){ //if has subdirectory, traverse subdirectories
        for (int i = 0; i < curr->numSubDirs(); i++){
            DirNode *next = curr->getSubDir(i);
            indexHelper(next, path + "/");
        }
    }
    if(curr->hasFiles()){ //if has files, print the filenames
        for (int i = 0; i < curr->numFiles(); i++){
            string pathname = path + "/" + curr->getFile(i);
            processFile(pathname);
        }
    }
}

/*
name: processFile
input: a string representing the location of the file
output: void
purpose: adds each line to vector<> lines for later searching and querying
effect: adds every line in the file to vector<> lines
*/
void Gerp::processFile(string filename){
    ifstream file(filename);
    string line = "";
    int lineNumber = 1; //keeps track of line number in file
    while(getline(file, line)){ //goes thru file line by line
        string fullLine = filename + ":" + to_string(lineNumber) + ": " + line;
        
        int lineLocation = lines.size(); //finds overall line number

        stringstream ss(line);
        string word = "";
        while(ss >> word){ //goes through each word in the line
            word = stripNonAlphaNum(word);
            uppercase.add(word, lineLocation); //adds to the uppercase hashmap
            toLowercase(word);
            lowercase.add(word, lineLocation); //adds to the lowercase hashmap
        }
        lineNumber++;
        lines.push_back(fullLine);
    }
}

/*
name: tolowercase
input: a string word
output: void
purpose: turns a word into lowercase, and returns it
effect: turns the given word into lowercase
*/
void Gerp::toLowercase(string& word){
    for(char &c : word){
        c = tolower(c);
    }
}

/*
name: stripNonAlphaNum
input: string input representing the word you want to strip
output: the input string without trailing non-alpha-numeric chars
purpose: strips the trailing non-alpha-numeric chars from beginning
and end of input string
effect: none
*/
string Gerp::stripNonAlphaNum(string input){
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
HELPER FUCNTION FOR STRIPNONALPHANUM
name: isAlphaNumeric
input: char c
output: boolean representing if c is alphanumeric
purpose: determines if a char is alphanumeric
effect: none
*/
bool Gerp::isAlphaNumeric(char c){
    return (c >= 48 and c <= 57) or (c >= 65 and c <= 90) 
        or (c >= 97 and c <= 122); //checks bounds of all chars, and numbers
}