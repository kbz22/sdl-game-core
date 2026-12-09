#pragma once

#include <unordered_map>
#include <compare>
#include <cstdint>

namespace sgc::data
{
    using ValueType = uint64_t;

    template<class Tag>
    struct Id 
    {
        ValueType value{};

        constexpr Id() = default;
        explicit constexpr Id(ValueType v) : value(v) {}

        auto operator<=>(const Id&) const = default;

        constexpr Id& operator++()
        {
            ++value;
            return *this;
        }
        constexpr Id operator++(int)
        {
            Id old = *this;
            ++value;
            return old;
        }
    };
}

namespace std
{
    using sgc::data::Id, sgc::data::ValueType;

    template<class Tag>
    struct hash<Id<Tag>> 
    {
        std::size_t operator()(const Id<Tag>& id) const
        {
            return std::hash<ValueType>{}(id.value);
        }
    };
}