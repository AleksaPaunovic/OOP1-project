#include "StringstreamArgument.h"

StringstreamArgument::StringstreamArgument(ostringstream& ss) : ss(ss) {}

string StringstreamArgument::getText() {
	return ss.str();
}

