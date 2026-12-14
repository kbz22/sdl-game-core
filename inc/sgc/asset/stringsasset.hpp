#pragma once

#include "sgc/asset/binaryasset.hpp"

namespace sgc::asset
{
    //! this is also a placeholder
    struct StringsAsset : public BinaryAsset {};

    template<>
    struct AssetDeserializer<StringsAsset>
    {
        static BinaryAsset Deserialize(const std::vector<uint8_t>& bytes)
        {
            return AssetDeserializer<BinaryAsset>::Deserialize(bytes);
        }
    };

    template<>
    struct AssetSerializer<StringsAsset>
    {
        public:
            static std::vector<uint8_t> Serialize(const BinaryAsset &asset)
            {
                return AssetSerializer<BinaryAsset>::Serialize(asset);
            }
    };
}