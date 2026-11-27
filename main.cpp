#include "Command.h"
#include "DateTimeCommand.h"
#include "TimeCommand.h"
#include "DateCommand.h"
#include "FileCommand.h"
#include "TouchCommand.h"
#include "EchoCommand.h"
#include "WcCommand.h"

#include "Argument.h"
#include "LiteralArgument.h"
#include "FileArgument.h"
#include "ConsoleArgument.h"

#include "Reader.h"
#include "ConsoleReader.h"
#include "Parser.h"
#include "Prompt.h"

#include <iostream>
using namespace std;

int main() {
	Reader* reader = new ConsoleReader();
	Prompt* prompt = new Prompt();
	Parser* parser = new Parser(*prompt);
	

	while (true) {
		try {
			prompt->printPrompt();
			string line = reader->getLine();
			vector<Command*> cmds = parser->parseLine(line);

			for (Command* cmd : cmds) {
				cmd->execute();
				parser->clearOutputStream();
				delete cmd;
			}
			cout << endl;
		}
		catch (runtime_error& r) {
			break;
		}
		catch (const exception& e) {
			cout << e.what() << std::endl;
		}
	}

	delete reader;
	delete parser;
	delete prompt;

	return 0;
}