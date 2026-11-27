#include "FileCommand.h"
#include <filesystem>

FileCommand::FileCommand(const string& filename) : filename(filename) {}

bool FileCommand::fileExists(const string& filename) {
	if (filesystem::exists(filename)) {
		return true;
	}

    return false;
}
