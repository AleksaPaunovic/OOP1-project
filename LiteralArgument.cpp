#include "LiteralArgument.h"
#include <exception>


LiteralArgument::LiteralArgument(string arg) {
	if (arg[0] != '"' || arg[arg.length() - 1] != '"') {
		throw exception("Not valid literal");
	}

	text = arg.substr(1, arg.length() - 2);
}

string LiteralArgument::getText() {
	return text;
}
