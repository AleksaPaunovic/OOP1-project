#include "ConsoleArgument.h"
#include "ConsoleReader.h"
#include <string>
#include <iostream>

using namespace std;

string ConsoleArgument::getText() {
    //std::istream& in = cin;
    //std::string line;
    //char c;


    //while (in.get(c)) {
    //    line.push_back(c);
    //}

    // IMPORTANT: only clear if this was cin
    //if (&in == &std::cin) {
    //    std::cin.clear();
    //}

    //Reader* reader = new ConsoleReader();
    string result;
    //result = reader->readAll();
    char c;
    while (cin.get(c)) {
       result.push_back(c);
    }

    cin.clear();

    return result;
}
