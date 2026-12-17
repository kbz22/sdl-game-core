#pragma once

#include "sgc/asset/binaryasset.hpp"

namespace sgc::asset
{
    struct ExternalAsset : public BinaryAsset {};

    template<>
    struct AssetDeserializer<ExternalAsset>
    {
        static ExternalAsset Deserialize(const std::vector<uint8_t>& bytes)
        {
            return {AssetDeserializer<BinaryAsset>::Deserialize(bytes)};
        }
    };

    template<>
    struct AssetSerializer<ExternalAsset>
    {
        public:
            static std::vector<uint8_t> Serialize(const ExternalAsset &asset)
            {
                return AssetSerializer<BinaryAsset>::Serialize(asset);
            }
    };
}