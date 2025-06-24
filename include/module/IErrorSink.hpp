#pragma once
#include <exception>

class IErrorSink{
public:
    IErrorSink() = default;
    virtual ~IErrorSink() = default;
    virtual void throwException(std::exception_ptr) = 0;
};
