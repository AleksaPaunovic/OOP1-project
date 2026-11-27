#ifndef HEADCOMMAND_H
#define HEADCOMMAND_H

#include "TextCommand.h"

using namespace std;

// Reads the input stream and forwards only the first 'count' lines
// to the output stream. Remaining lines are discarded.
class HeadCommand : public TextCommand {
public:
	HeadCommand(Argument* arg, int count, ostream& out);
	void execute() override;

private:
	int count;
};

#endif