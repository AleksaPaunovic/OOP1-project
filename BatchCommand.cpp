#include "BatchCommand.h"
#include "FileNotFoundException.h"
#include "FileReader.h"
#include <fstream>
#include <string>
#include <iostream>

BatchCommand::BatchCommand(const string& filename, Parser& parser, ostream& out) : FileCommand(filename), parser(parser), out(out) {}

void BatchCommand::execute() {
	FileReader* reader = new FileReader(filename);
	string line;
	while (true) {
		try {
			line = reader->getLine();
		}
		catch (const std::runtime_error&) {
			break; // EOF — done
		}
		try{
			// each line is parsed and executed independently;
			// the batch command's own output stream is the default output
			// for commands that don't define their own redirection
			std::vector<Command*> cmds = parser.parseLine(line, out);
			for (Command* cmd : cmds) {
				cmd->execute();
				out << '\n';
				delete cmd;
			}
		}
		catch (const std::exception& e) {
			// errors on individual lines are reported but don't stop execution
			cout << e.what() << std::endl;
		}
	}
}