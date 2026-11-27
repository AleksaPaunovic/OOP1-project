#ifndef LITERALARGUMENT_H
#define LITERALARGUMENT_H

#include "Argument.h"
#include <string>

using namespace std;

class LiteralArgument : public Argument {
public:
	LiteralArgument(string arg);

	virtual string getText() override;
private:
	string text;
};

#endif