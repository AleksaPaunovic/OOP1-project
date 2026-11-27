#include "DateCommand.h"
#include <iostream>

using namespace std;

void DateCommand::print() {
	out << datetime.tm_mday << "." << datetime.tm_mon + 1 << "." << datetime.tm_year + 1900 << ".";
}
