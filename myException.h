#pragma once
#include <exception>

namespace kwonyonje2649061
{
    class myException : std::exception
    {
        std::string message;
    public:
        myException(const std::string& m= "exception message"): message{m} {}
        const std::string& getMessage() const {return message;}
    };
}