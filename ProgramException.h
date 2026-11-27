#ifndef PROGRAMEXCEPTION_H
#define PROGRAMEXCEPTION_H

#include <exception>
#include <string>

using namespace std;

class ProgramException : public exception {
public:
    ProgramException(string msg) : mMessage(msg) {}
    const char* what() const noexcept override { return mMessage.c_str(); }
protected:
    std::string mMessage;
};

#endif