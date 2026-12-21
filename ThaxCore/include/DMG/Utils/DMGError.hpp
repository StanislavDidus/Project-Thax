#pragma once
#include <stdexcept>

namespace dmg
{
    class DMGError : public std::runtime_error
    {
    public:
        explicit DMGError(const std::string& msg)
            : std::runtime_error(msg)
        {}

        [[nodiscard]] const char* what() const noexcept override
        {
            return std::runtime_error::what();
        }
    };
}