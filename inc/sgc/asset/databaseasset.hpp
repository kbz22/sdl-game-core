#pragma once

#include "sgc/asset/binaryasset.hpp"

namespace sgc::asset
{
    //! this is a placeholder
    struct DatabaseAsset : public BinaryAsset {};

    template<>
    struct AssetDeserializer<DatabaseAsset>
    {
        static DatabaseAsset Deserialize(const std::vector<uint8_t>& bytes)
        {
            return {AssetDeserializer<BinaryAsset>::Deserialize(bytes)};
        }
    };

    template<>
    struct AssetSerializer<DatabaseAsset>
    {
        public:
            static std::vector<uint8_t> Serialize(const DatabaseAsset &asset)
            {
                return AssetSerializer<BinaryAsset>::Serialize(asset);
            }
    };
}