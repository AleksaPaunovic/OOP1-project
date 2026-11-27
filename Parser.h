#ifndef PARSER_H
#define PARSER_H

#include "Prompt.h"
#include "Command.h"
#include "Argument.h"
#include <string>
#include <vector>
#include <set>
#include <sstream>
#include <iostream>
#include <memory>
using namespace std;

class Parser {
public:
	Parser(Prompt& prompt);

	vector<Command*> parseLine(const string& line, ostream& defaultOut = cout);

	void clearOutputStream();
	void clearPipeStreams();

private:
	vector<string> tokenize(const string& line);
	vector<string> pipeSplit(const string& line);
	Argument* createArgument(const vector<string>& tokens, int pos);
	Command* parseCommand(const vector<string>& tokens, Argument* arg, ostream& out);

	ostream& resolveOutputStream(vector<std::string>& tokens, ostream& defaultOut);
	Argument* resolveInputStream(vector<string>& tokens);

	Command* parseFileCommand(const vector<string>& tokens, ostream& output);
	Command* parseDateTimeCommand(const vector<string>& tokens, ostream& output);
	Command* parseTextCommand(const vector<string>& tokens, Argument* redirectedInput, ostream& output);
	Command* parseOtherCommand(const vector<string>& tokens);

	set<string> fileCommands;
	set<string> dateTimeCommands;
	set<string> textCommands;
	set<string> otherCommands;

	Prompt& prompt;

	//vector<std::unique_ptr<std::ostringstream>> pipeStreams;
	vector<ostringstream*> pipeStreams;
	ofstream* currentFileStream;
	//unique_ptr<ofstream> currentFileStream;
};

#endif