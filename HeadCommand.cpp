#include "HeadCommand.h"
#include <sstream>
#include <string>

HeadCommand::HeadCommand(Argument* arg, int count, std::ostream& out) : TextCommand(arg, out), count(count) {}

void HeadCommand::execute() {
	string text = arg->getText();
	istringstream ss(text);
	string line;
	int counter = 0;

	while (counter < count && getline(ss, line)) {
		out << line << '\n';
		counter++;
	}
}
