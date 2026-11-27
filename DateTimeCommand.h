#ifndef DATETIMECOMMAND_H
#define DATETIMECOMMAND_H

#include "OutputCommand.h"
#include <ctime>
#include <iostream>

using namespace std;

class DateTimeCommand : public OutputCommand {
public:
	using OutputCommand::OutputCommand;
	virtual void execute() override;

protected:

	virtual void getDateAndTime();
	virtual void print() = 0;

	time_t timestamp;
	struct tm datetime;
};

#endif