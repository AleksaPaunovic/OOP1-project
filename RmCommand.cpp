#include "RmCommand.h"
#include "ProgramException.h"
#include <filesystem>

RmCommand::RmCommand(const string& filename) : FileCommand(filename) {}

void RmCommand::execute() {
	if (!fileExists(filename)) {
		throw ProgramException("rm: file not found: " + filename);
	}

	if (!filesystem::remove(filename)) {
		throw ProgramException("rm: cannot remove file: " + filename);
	}
}
