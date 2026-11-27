#ifndef BATCHCOMMAND_H
#define BATCHCOMMAND_H

#include "FileCommand.h"
#include "Parser.h"
#include <ostream>

using namespace std;

// Reads a file line by line and executes each line as a command,
// using the same Parser instance as the rest of the interpreter.
class BatchCommand : public FileCommand {
public:
	BatchCommand(const string& filename, Parser& parser, ostream& out);
	void execute() override;

private:
	Parser& parser;
	ostream& out;
};

#endif