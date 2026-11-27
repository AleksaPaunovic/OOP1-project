#ifndef FILECOMMAND_H
#define FILECOMMAND_H

#include "Command.h"
#include <string>
#include <fstream>

using namespace std;

class FileCommand : public Command {
public:
	virtual void execute() = 0;

protected:
	FileCommand(const string& filename);
	bool fileExists(const string& filename);

	string filename;
};

#endif