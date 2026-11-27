#include "FileReader.h"
#include "FileNotFoundException.h"

#include <fstream>
/*
FileReader::FileReader(const string& filename) {
	ifstream* file = new ifstream(filename);

	if (!file) {
		throw FileNotFoundException();
	}

	input = file;
}*/

FileReader::FileReader(const std::string& filename) : file(filename) {
	if (!file) throw FileNotFoundException();
	input = &file;
}