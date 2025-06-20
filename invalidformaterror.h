#ifndef INVALIDFORMATERROR_H
#define INVALIDFORMATERROR_H

#include <stdexcept>
#include <string>

class InvalidFormatError : public std::runtime_error
{
public:
    explicit InvalidFormatError(const std::string &what) : std::runtime_error(what)
    {}

    explicit InvalidFormatError(const char *what) : std::runtime_error(what)
    {}
};

#endif // INVALIDFORMATERROR_H
