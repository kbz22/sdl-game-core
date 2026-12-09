#include "sgc/asset/tilesetasset.hpp"
#include "sgc/asset/assetruntimes.hpp"
#include "sgc/data/serialization.hpp"
#include "sgc/data/runtimebuilder.hpp"
#include "sgc/data/resourcemanager.hpp"
#include <string>

using   sgc::asset::TilesetAsset,
        sgc::asset::AssetDeserializer,
        sgc::asset::AssetSerializer,
        sgc::data::RuntimeBuilder;

std::vector<uint8_t> sgc::asset::AssetSerializer<sgc::asset::TilesetAsset>::Serialize(const sgc::asset::TilesetAsset &asset)
{
    sgc::data::BinaryWriter writer{};

    writer.Write(asset.imageId);
    writer.Write(asset.tileSize.x);
    writer.Write(asset.tileSize.y);

    return writer.buffer;    
}

sgc::asset::TilesetAsset sgc::asset::AssetDeserializer<sgc::asset::TilesetAsset>::Deserialize(const std::vector<uint8_t> &data)
{
    static sgc::asset::TilesetAsset tilesetAsset;

    std::memcpy(&tilesetAsset, data.data(), sizeof(sgc::asset::TilesetAsset));

    return tilesetAsset;
}

template<>
std::shared_ptr<void> sgc::data::RuntimeBuilder<TilesetAsset>::Build(const TilesetAsset &asset, const RuntimeBuilderContext &context)
{
    auto image = context.manager->Get<sgc::graphics::Image>(asset.imageId);

    if(image == nullptr)
    {
        throw RuntimeBuilderFailure("failed to get image");
    }

    auto imageSize = image->GetSize();

    if( imageSize.x < asset.tileSize.x ||
        imageSize.y < asset.tileSize.y ||
        imageSize.x % asset.tileSize.x != 0 ||
        imageSize.y % asset.tileSize.y != 0
    ) 
    {
        throw RuntimeBuilderFailure("invalid image dimensions for this tileset asset.");
    }

    auto tileset = std::make_shared<sgc::graphics::Tileset>(image, asset.tileSize);

    return tileset;
}