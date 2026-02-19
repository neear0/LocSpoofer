#pragma once
#include <string>

namespace spoofer
{
    template<typename T>
    struct result
    {
        T value{};
        std::string error{};
        bool success = true;

        static result failure(std::string msg)
        {
            return { {}, std::move(msg), false };
        }
    };

    template<>
    struct result<void>
    {
        std::string error{};
        bool success = true;

        static result failure(std::string msg)
        {
            return { std::move(msg), false };
        }
    };
}