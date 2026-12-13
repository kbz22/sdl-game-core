#pragma once

#include "sgc/asset/assetserializer.hpp"
#include "sgc/asset/assetdeserializer.hpp"
#include <vector>

namespace sgc::asset {

    // This is basically a wrapper for a PNG
    struct ImageAsset
    {
        std::vector<uint8_t> data;
    };

    // this is so my stupid approach with RuntimeBuilder doesn't need changing
    struct ImageResourceAsset : public ImageAsset {}; 

    template<>
    struct AssetSerializer<ImageAsset>
    {
        public:
            static std::vector<uint8_t> Serialize(const ImageAsset &asset);
    };

    template<>
    struct AssetDeserializer<ImageAsset>
    {
        public:
            static ImageAsset Deserialize(const std::vector<uint8_t> &data);
    };

}