#ifndef PROMPTCOMMAND_H
#define PROMPTCOMMAND_H

#include "Command.h"
#include "Prompt.h"
#include <string>

using namespace std;

class PromptCommand : public Command {
public:
	PromptCommand(const string& newPrompt, Prompt& prompt);
	void execute() override;

private:
	string newPrompt;
	Prompt& prompt;
};

#endif