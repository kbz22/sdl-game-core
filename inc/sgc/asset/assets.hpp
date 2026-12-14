#pragma once

#include "sgc/asset/unknownasset.hpp"
#include "sgc/asset/mapasset.hpp"
#include "sgc/asset/tilesetasset.hpp"
#include "sgc/asset/imageasset.hpp"
#include "sgc/asset/metadataasset.hpp"
#include "sgc/asset/externalasset.hpp"
#include "sgc/asset/databaseasset.hpp"
#include "sgc/asset/stringsasset.hpp"

#include <variant>

namespace sgc::asset
{
    using AssetVariant = std::variant<
        std::shared_ptr<sgc::asset::UnknownAsset>,
        std::shared_ptr<sgc::asset::MapAsset>,
        std::shared_ptr<sgc::asset::TilesetAsset>,
        std::shared_ptr<sgc::asset::ImageAsset>,
        std::shared_ptr<sgc::asset::DatabaseAsset>,
        std::shared_ptr<sgc::asset::StringsAsset>,
        std::shared_ptr<sgc::asset::AssetMetadata>,
        std::shared_ptr<sgc::asset::ExternalAsset>
    >;
}
