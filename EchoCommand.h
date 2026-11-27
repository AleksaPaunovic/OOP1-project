#ifndef ECHOCOMMAND_H
#define ECHOCOMMAND_H

#include "TextCommand.h"

class EchoCommand : public TextCommand {
public:
	EchoCommand(Argument* arg, ostream& outputStream);

	virtual void execute() override;
};

#endif
