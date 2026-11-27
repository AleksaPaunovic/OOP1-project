#ifndef DATECOMMAND_H
#define DATECOMMAND_H

#include "DateTimeCommand.h"

class DateCommand : public DateTimeCommand {
public:
	using DateTimeCommand::DateTimeCommand;
protected:
	virtual void print() override;
};

#endif

