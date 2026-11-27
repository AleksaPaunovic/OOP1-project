#include "FileArgument.h"
#include "FileNotFoundException.h"
#include "FileReader.h"
#include <fstream>


using namespace std;

FileArgument::FileArgument(string arg) : filename(arg) {
}

string FileArgument::getText() {
	/*
	ifstream file(filename);

	if (!file) {
		throw FileNotFoundException();
	}
	
	string text;
	char c;
	while (file.get(c)) {
		text += c;
	}

	file.close();
	*/

	Reader* reader = new FileReader(filename);
	string text = reader->readAll();

	delete reader;

	return text;
}
