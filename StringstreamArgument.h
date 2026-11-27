#ifndef STRINGSTREAMARGUMENT_H
#define STRINGSTREAMARGUMENT_H

#include "Argument.h"
#include <sstream>

using namespace std;

class StringstreamArgument : public Argument {
public:
    StringstreamArgument(ostringstream& ss);
    string getText() override;
private:
    ostringstream& ss;
};

#endif