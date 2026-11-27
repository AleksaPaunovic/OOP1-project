#ifndef FILEARGUMENT_H
#define FILEARGUMENT_H

#include "Argument.h"
#include <string>
#include <fstream>

using namespace std;

class FileArgument : public Argument {
public:
	FileArgument(string arg);

	virtual string getText() override;

private:
	string filename;
};

#endif