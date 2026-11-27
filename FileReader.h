#ifndef FILEREADER_H
#define FILEREADER_H

#include "Reader.h"
#include <fstream>

class FileReader : public Reader {
public:
	FileReader(const string& filename);

private:
	ifstream file;
};

#endif