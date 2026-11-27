#include "TextCommand.h"

TextCommand::~TextCommand() {
	delete arg;
}

TextCommand::TextCommand(Argument* arg, ostream& outputStream) : OutputCommand(outputStream), arg(arg) {}
