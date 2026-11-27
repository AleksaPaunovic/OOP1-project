#ifndef READER_H
#define READER_H

#include <string>
#include <istream>
using namespace std;

class Reader {
public:
	//Reader();

	string getLine();
	string readAll();
protected:
	istream* input;
};

#endif