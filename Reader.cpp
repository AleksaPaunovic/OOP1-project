#include "Reader.h"

#include <string>
#include <iostream>
#include <fstream>
using namespace std;

//Reader::Reader() : input(input) {}

string Reader::getLine() {
	const int MAX_LENGTH = 512;
	string line;
	if (!getline(*input, line))
		throw runtime_error("EOF");
	if ((int)line.size() > MAX_LENGTH)
		line = line.substr(0, MAX_LENGTH);
	return line;
}

string Reader::readAll() {
	string line;
	char c;
	while (input->get(c)) {
		line.push_back(c);
	}
	return line;
}
