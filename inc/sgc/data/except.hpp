#pragma once

#include <stdexcept>

namespace sgc::data
{
    class PackageAssetNotFound : public std::runtime_error
    {
        public:
            PackageAssetNotFound(const std::string &message) : std::runtime_error{message} {}
    };

    class CacheAssetAlreadyExists : public std::runtime_error
    {
        public:
            CacheAssetAlreadyExists(const std::string &message) : std::runtime_error{message} {}
    };

    class RuntimeCreationFailure : public std::runtime_error
    {
        public:
            RuntimeCreationFailure(const std::string &message) : std::runtime_error{message} {}
    };

    class RuntimeBuilderFailure : public std::runtime_error
    {
        public:
            RuntimeBuilderFailure(const std::string &message) : std::runtime_error{message} {}
    };
}