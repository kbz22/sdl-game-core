#pragma once

#include "sgc/asset/binaryasset.hpp"
#include "sgc/asset/mapasset.hpp"
#include "sgc/asset/tilesetasset.hpp"
#include "sgc/asset/imageasset.hpp"
#include "sgc/asset/metadataasset.hpp"

#include <variant>

namespace sgc::asset
{
    struct UnknownAsset : public BinaryAsset {};
    struct ExternalAsset : public BinaryAsset {};

    using AssetVariant = std::variant<
        std::shared_ptr<sgc::asset::UnknownAsset>,
        std::shared_ptr<sgc::asset::MapAsset>,
        std::shared_ptr<sgc::asset::TilesetAsset>,
        std::shared_ptr<sgc::asset::ImageAsset>,
        std::shared_ptr<sgc::asset::AssetMetadata>,
        std::shared_ptr<sgc::asset::ExternalAsset>
    >;
}
