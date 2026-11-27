#ifndef OUTPUTCOMMAND_H
#define OUTPUTCOMMAND_H

#include "Command.h"
#include <iostream>

using namespace std;

class OutputCommand : public Command {
public:
	OutputCommand(ostream& outputStream);
	virtual void execute() = 0;
protected:
	ostream& out;
};

#endif