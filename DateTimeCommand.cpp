#include "DateTimeCommand.h"
#include <ctime>


void DateTimeCommand::execute() {
	getDateAndTime();
	print();
}

void DateTimeCommand::getDateAndTime() {
	timestamp = time(NULL);
	datetime = *localtime(&timestamp);
}