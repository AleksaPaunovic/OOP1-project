#ifndef FILENOTFOUNDEXCEPTION_H
#define FILENOTFOUNDEXCEPTION_H

#include "ProgramException.h"
#include <exception>

using namespace std;

class FileNotFoundException : public ProgramException {
public:
	FileNotFoundException() : ProgramException("File not found") {}
};

#endif