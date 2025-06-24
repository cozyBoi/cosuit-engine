#pragma once
#include <exception>

class IErrorSink{
public:
    IErrorSink(){}
    ~IErrorSink(){};
    virtual void throwException(std::exception_ptr);
};
