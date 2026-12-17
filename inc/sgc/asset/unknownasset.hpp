#pragma once

#include "sgc/asset/binaryasset.hpp"

namespace sgc::asset
{
    struct UnknownAsset : public BinaryAsset {};

    template<>
    struct AssetDeserializer<UnknownAsset>
    {
        static UnknownAsset Deserialize(const std::vector<uint8_t>& bytes)
        {
            return {AssetDeserializer<BinaryAsset>::Deserialize(bytes)};
        }
    };

    template<>
    struct AssetSerializer<UnknownAsset>
    {
        public:
            static std::vector<uint8_t> Serialize(const UnknownAsset &asset)
            {
                return AssetSerializer<BinaryAsset>::Serialize(asset);
            }
    };
}