#ifndef PROMPT_H
#define PROMPT_H

#include <string>

using namespace std;

class Prompt {
public:
	Prompt();
	string getPrompt();
	void setPrompt(string p);
	void printPrompt();
private:
	string prompt;
};

#endif