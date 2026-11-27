#include "PromptCommand.h"

PromptCommand::PromptCommand(const string& newPrompt, Prompt& prompt) : newPrompt(newPrompt), prompt(prompt) {}

void PromptCommand::execute() {
	prompt.setPrompt(newPrompt);
}
