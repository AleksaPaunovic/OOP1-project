#include "Prompt.h"
#include <iostream>

using namespace std;

Prompt::Prompt() : prompt("$") {}

string Prompt::getPrompt() {
	return prompt;
}

void Prompt::setPrompt(string p) {
	prompt = p;
}

void Prompt::printPrompt() {
	cout << getPrompt() << " ";
}
