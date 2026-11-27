#ifndef CONSOLEARGUMENT_H
#define CONSOLEARGUMENT_H

#include "Argument.h"
#include <string>

using namespace std;

class ConsoleArgument : public Argument {
public:
	//reads from a standard input until reaching EOF, returns a string
	virtual string getText() override;
};

#endif
