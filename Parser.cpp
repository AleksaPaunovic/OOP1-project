#include "Parser.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <vector>

#include "DateCommand.h"
#include "TimeCommand.h"
#include "EchoCommand.h"
#include "TouchCommand.h"
#include "WcCommand.h"
#include "BatchCommand.h"
#include "RmCommand.h"
#include "TruncateCommand.h"
#include "TrCommand.h"
#include "HeadCommand.h"
#include "PromptCommand.h"
#include "LiteralArgument.h"
#include "FileArgument.h"
#include "ConsoleArgument.h"
#include "StringstreamArgument.h"

#include "ProgramException.h"

using namespace std;

Parser::Parser(Prompt& prompt) : currentFileStream(nullptr), prompt(prompt) {
	fileCommands = { "touch", "truncate", "rm", "batch" };
	dateTimeCommands = { "date", "time" };
	textCommands = { "echo", "wc", "tr", "head" };
	otherCommands = { "prompt" };
}

vector<Command*> Parser::parseLine(const string& line, ostream& defaultOut) {
	clearPipeStreams();
	clearOutputStream();

	vector<string> segments = pipeSplit(line);
	if (segments.empty()) return {};

	bool isPipe = segments.size() > 1;
	vector<Command*> commands;

	for (int i = 0; i < (int)segments.size(); i++) {
		bool isFirst = (i == 0);
		bool isLast = (i == segments.size() - 1);

		vector<string> tokens = tokenize(segments[i]);
		if (tokens.empty()) {
			throw ProgramException("Syntax error: empty pipe segment");
		}
			
		ostream* out;
		if (isLast) {
			out = &resolveOutputStream(tokens, defaultOut);
		}
		else {
			ostringstream* oss = new ostringstream;
			pipeStreams.push_back(oss);
			out = oss;
		}

		Argument* input;
		if (isPipe && !isFirst) {
			Argument* redirected = resolveInputStream(tokens);
			if (redirected != nullptr) {
				delete redirected;
				throw ProgramException(
					"Semantic error: pipe input conflicts with < redirection");
			}
			input = new StringstreamArgument(*pipeStreams[i - 1]);
		}
		else {
			input = resolveInputStream(tokens);
		}

		const string& name = tokens[0];
		if (isPipe && !isFirst && dateTimeCommands.count(name)) {
			delete input;
			throw ProgramException(
				"Semantic error: " + name + " has no input, must be first in pipe");
		}
		if (isPipe && !isLast && fileCommands.count(name)) {
			delete input;
			throw ProgramException(
				"Semantic error: " + name + " has no output, must be last in pipe");
		}

		commands.push_back(parseCommand(tokens, input, *out));
	}

	return commands;
}

Command* Parser::parseCommand(const vector<string>& tokens, Argument* arg, ostream& out) {
	
	const string& name = tokens[0];

	if (fileCommands.find(name) != fileCommands.end()) {
		delete arg;
		return parseFileCommand(tokens, out);
	}
		
	if (dateTimeCommands.find(name) != dateTimeCommands.end()) {
		delete arg;
		return parseDateTimeCommand(tokens, out);
	}

	if (textCommands.find(name) != textCommands.end()) {
		return parseTextCommand(tokens, arg, out);
	}

	if (otherCommands.find(name) != otherCommands.end()) {
		delete arg;
		return parseOtherCommand(tokens);
	}

	delete arg;
	throw ProgramException("Unknown command: " + name);
}

void Parser::clearOutputStream() {
	if (currentFileStream) {
		delete currentFileStream;
		currentFileStream = nullptr;
	}
}

void Parser::clearPipeStreams() {
	for (ostringstream* ss : pipeStreams) {
		delete ss;
	}
	pipeStreams.clear();
}

vector<string> Parser::tokenize(const string& line) {
	vector<string> tokens;
	string current;
	bool isLiteral = false;

	for (char c : line) {
		if (c == '"') {
			if (isLiteral) {
				isLiteral = false;
				current.push_back(c);
			}
			else {
				isLiteral = true;
				current.push_back(c);
			}
		}
		else if (isspace(c) && !isLiteral) {
			if (!current.empty()) {
				tokens.push_back(current);
				current.clear();
			}
		}
		else {
			current.push_back(c);
		}
	}

	if (!current.empty()) {
		tokens.push_back(current);
	}

	return tokens;
}

vector<string> Parser::pipeSplit(const string& line) {
	vector<string> segments;
	string current;
	bool isLiteral = false;

	for (char c : line) {
		if (c == '"') {
			if (isLiteral) {
				isLiteral = false;
				current.push_back(c);
			}
			else {
				isLiteral = true;
				current.push_back(c);
			}
		}
		else if (c == '|' && !isLiteral) {
			if (!current.empty()) {
				segments.push_back(current);
				current.clear();
			}
		}
		else {
			current.push_back(c);
		}
	}

	if (!current.empty()) {
		segments.push_back(current);
	}

	return segments;
}

Argument* Parser::createArgument(const vector<string>& tokens, int pos) {
	if (pos < tokens.size()) {
		string arg = tokens[pos];
		if (arg[0] == '"' && arg[arg.length() - 1] == '"') {
			return new LiteralArgument(arg);
		}
		else {
			return new FileArgument(arg);
		}
	}
	else {
		return new ConsoleArgument();
	}
}

ostream& Parser::resolveOutputStream(vector<string>& tokens, ostream& defaultOut) {
	for (int i = 1; i < tokens.size(); i++) {
		const string& token = tokens[i];
		bool isAppend = false, isWrite = false;

		if (token.size() == 1) {
			isWrite = token[0] == '>';
		}
		else {
			isAppend = token.substr(0, 2) == ">>";
			isWrite = !isAppend && token[0] == '>';
		}
		if (!isAppend && !isWrite) continue;

		int symbolLen = isAppend ? 2 : 1;
		string filename;

		if (token.length() > symbolLen) {
			// glued form: ">file.txt" or ">>file.txt"
			filename = token.substr(symbolLen);
			tokens.erase(tokens.begin() + i);
		}
		else {
			// spaced form: "> file.txt" or ">> file.txt"
			if (i + 1 >= (int)tokens.size())
				throw ProgramException("Expected filename after output redirection");
			filename = tokens[i + 1];
			tokens.erase(tokens.begin() + i, tokens.begin() + i + 2);
		}

		auto mode = isAppend ? (ios::out | ios::app) : ios::out;
		//currentFileStream = make_unique<ofstream>(filename, mode);
		currentFileStream = new ofstream(filename, mode);
		if (!*currentFileStream)
			throw ProgramException("Cannot open output file: " + filename);

		return *currentFileStream;
	}

	return defaultOut;
}

Argument* Parser::resolveInputStream(vector<string>& tokens) {
	for (int i = 1; i < tokens.size(); i++) {
		const string& token = tokens[i];
		if (!(token[0] == '<')) continue;

		string filename;

		if (token.length() > 1) {
			// glued form: "<file.txt"
			filename = token.substr(1);
			tokens.erase(tokens.begin() + i);
		}
		else {
			// spaced form: "< file.txt"
			if (i + 1 >= (int)tokens.size())
				throw ProgramException("Expected filename after input redirection");
			filename = tokens[i + 1];
			tokens.erase(tokens.begin() + i, tokens.begin() + i + 2);
		}

		return new FileArgument(filename);
	}

	return nullptr;
}

Command* Parser::parseFileCommand(const vector<string>& tokens, ostream& out) {
	const string& name = tokens[0];

	if (name == "batch") {
		if (tokens.size() != 2)
			throw ProgramException("Syntax error: batch requires exactly one filename");

		return new BatchCommand(tokens[1], *this, out);
	}

	if (tokens.size() != 2)
		throw ProgramException(
			"Syntax error: " + name + " requires exactly one filename");

	if (name == "touch")    return new TouchCommand(tokens[1]);
	if (name == "truncate") return new TruncateCommand(tokens[1]);
	if (name == "rm")       return new RmCommand(tokens[1]);

	throw ProgramException("Unknown file command: " + name);
}

Command* Parser::parseDateTimeCommand(const vector<string>& tokens, ostream& out) {
	if (tokens.size() != 1)
		throw ProgramException("Syntax error: " + tokens[0] + " takes no arguments");

	if (tokens[0] == "date") return new DateCommand(out);
	if (tokens[0] == "time") return new TimeCommand(out);

	throw ProgramException("Unknown date/time command: " + tokens[0]);
}

Command* Parser::parseTextCommand(const vector<string>& tokens, Argument* input, ostream& out) {
	const string& name = tokens[0];

	if (name == "echo") {
		if (tokens.size() > 2)
			throw ProgramException("Syntax error: echo takes at most one argument");
		if (input && tokens.size() == 2)
			throw ProgramException(
				"Semantic error: echo cannot have both an argument and input redirection");

		Argument* arg = input ? input : createArgument(tokens, 1);
		return new EchoCommand(arg, out);
	}

	if (name == "wc") {
		if (tokens.size() < 2)
			throw ProgramException("Syntax error: wc requires an option (-w or -c)");

		const string& option = tokens[1];
		if (option != "-w" && option != "-c")
			throw ProgramException("Unknown option for wc: " + option);
		if (tokens.size() > 3)
			throw ProgramException("Syntax error: wc takes at most one argument");
		if (input && tokens.size() == 3)
			throw ProgramException(
				"Semantic error: wc cannot have both an argument and input redirection");

		Argument* arg = input ? input : createArgument(tokens, 2);
		return new WcCommand(option, arg, out);
	}

	if (name == "tr") {
		// format: tr [argument] -"what" ["with"]
		// the -"what" token starts with - followed immediately by a quoted string
		// find the -"what" token — it may be at position 1 (no arg) or 2 (with arg)
		int    whatPos = -1;
		for (int i = 1; i < (int)tokens.size(); i++) {
			if (tokens[i].size() >= 3 &&
				tokens[i][0] == '-' &&
				tokens[i][1] == '"' &&
				tokens[i].back() == '"')
			{
				whatPos = i;
				break;
			}
		}

		if (whatPos == -1)
			throw ProgramException(
				"Syntax error: tr requires -\"what\" option");

		// extract what string (strip leading -" and trailing ")
		string what = tokens[whatPos].substr(2, tokens[whatPos].size() - 3);

		// optional 'with' is the token immediately after -"what"
		string with;
		int    withPos = whatPos + 1;
		if (withPos < (int)tokens.size()) {
			const string& withToken = tokens[withPos];
			if (withToken.front() == '"' && withToken.back() == '"')
				with = withToken.substr(1, withToken.size() - 2);
			else
				throw ProgramException(
					"Syntax error: tr 'with' argument must be quoted");
		}

		// argument (input source) is the token before -"what", if present
		bool hasDirectArg = (whatPos == 2);
		if (input && hasDirectArg)
			throw ProgramException(
				"Semantic error: tr cannot have both an argument and input redirection");

		Argument* arg = input ? input : (hasDirectArg
			? createArgument(tokens, 1)
			: new ConsoleArgument());
		return new TrCommand(arg, what, with, out);
	}

	if (name == "head") {
		// format: head -ncount [argument]
		// option is -n followed immediately by up to 5 digits, e.g. -n10
		if (tokens.size() < 2)
			throw ProgramException("Syntax error: head requires -n option");

		const string& option = tokens[1];
		if (option.size() < 3 ||
			option[0] != '-' ||
			option[1] != 'n' ||
			option.size() > 7) // -n + up to 5 digits = 7 chars max
			throw ProgramException(
				"Syntax error: head option must be -n followed by up to 5 digits");

		// validate all chars after -n are digits
		for (int i = 2; i < (int)option.size(); i++) {
			if (!isdigit(option[i]))
				throw ProgramException(
					"Syntax error: head -n must be followed by digits only");
		}

		int count = stoi(option.substr(2));

		if (tokens.size() > 3)
			throw ProgramException("Syntax error: head takes at most one argument");
		if (input && tokens.size() == 3)
			throw ProgramException(
				"Semantic error: head cannot have both an argument and input redirection");

		Argument* arg = input ? input : createArgument(tokens, 2);
		return new HeadCommand(arg, count, out);
	}

	delete input;
	throw ProgramException("Unknown text command: " + name);
}

Command* Parser::parseOtherCommand(const vector<string>& tokens) {
	const string& name = tokens[0];

	if (name == "prompt") {
		if (tokens.size() != 2)
			throw ProgramException(
				"Syntax error: prompt requires exactly one quoted argument");
		const string& arg = tokens[1];
		if (arg.front() != '"' || arg.back() != '"')
			throw ProgramException(
				"Syntax error: prompt argument must be quoted");

		string newPrompt = arg.substr(1, arg.size() - 2);
		return new PromptCommand(newPrompt, prompt);
	}

	throw ProgramException("Unknown command: " + name);
}