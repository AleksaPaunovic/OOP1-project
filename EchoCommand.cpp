#include "EchoCommand.h"
#include <iostream>

using namespace std;

EchoCommand::EchoCommand(Argument* arg, ostream& outputStream) : TextCommand(arg, outputStream) {}

void EchoCommand::execute() {
	out << arg->getText();
}
