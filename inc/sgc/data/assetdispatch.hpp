#pragma once

#include "sgc/data/asset.hpp"
#include "sgc/asset/assets.hpp"

namespace sgc::data
{
    using sgc::asset::AssetVariant;

    template <std::size_t I = 0, typename F>
    void AssetDispatch(AssetType assetType, F &&fun) 
    {
        if constexpr (I < std::variant_size_v<AssetVariant>)
        {
            if (static_cast<std::size_t>(assetType) == I)
            {
                fun(std::type_identity<std::variant_alternative_t<I, AssetVariant>>{});
            }
            else
            {
                AssetDispatch<I + 1>(assetType, std::forward<F>(fun));
            }
        }
        else
        {
            throw std::logic_error("unknown asset type");
        }
    }

    static_assert(
        static_cast<std::size_t>(AssetType::Count) == std::variant_size_v<AssetVariant>,
        "AssetId::Count is not equal to the variant size"
    );
}