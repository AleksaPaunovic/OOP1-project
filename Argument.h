#ifndef ARGUMENT_H
#define ARGUMENT_H

#include <string>

using namespace std;


//Abstract class that represents a source for an argument
class Argument {
public:

	//returns a string that commands use as argument
	virtual string getText() = 0;

	virtual ~Argument() = default;
};

#endif