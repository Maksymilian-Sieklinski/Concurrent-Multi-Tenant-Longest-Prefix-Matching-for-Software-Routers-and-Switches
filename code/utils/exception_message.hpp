#pragma once
#include <exception>
#include <string>

namespace utils
{

inline auto formatException(const std::exception_ptr &anException) -> std::string
{
    try
    {
        std::rethrow_exception(anException);
    }
    catch (const std::exception &myException)
    {
        return myException.what();
    }
    catch (...)
    {
        return "non-standard exception";
    }
}

} // namespace utils
