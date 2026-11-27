#ifndef RMCOMMAND_H
#define RMCOMMAND_H

#include "FileCommand.h"

using namespace std;

class RmCommand : public FileCommand {
public:
	RmCommand(const string& filename);
	void execute() override;
};

#endif