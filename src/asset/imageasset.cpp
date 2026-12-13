#include "sgc/asset/imageasset.hpp"
#include "sgc/data/runtimebuilder.hpp"
#include "sgc/data/except.hpp"
#include "sgc/graphics/imageresource.hpp"

using   sgc::asset::AssetDeserializer,
        sgc::asset::AssetSerializer,
        sgc::graphics::Image,
        sgc::graphics::ImageResource,
        sgc::asset::ImageAsset,
        sgc::asset::ImageResourceAsset;

std::vector<uint8_t> AssetSerializer<ImageAsset>::Serialize(const ImageAsset &asset)
{   
    return asset.data;
}

sgc::asset::ImageAsset AssetDeserializer<ImageAsset>::Deserialize(const std::vector<uint8_t> &data)
{
    ImageAsset imageAsset;

    imageAsset.data = data;

    return imageAsset;
}

template<>
std::shared_ptr<void> sgc::data::RuntimeBuilder<ImageAsset>::Build(const ImageAsset &asset, const RuntimeBuilderContext &context)
{
    auto image = std::make_shared<Image>();

    if(!(image->LoadTexture(context.renderer, asset.data))) 
    {
        throw RuntimeBuilderFailure("failed to load image");
    }

    auto imageSize = image->GetSize();

    if(imageSize.x <= 0 || imageSize.y <= 0) 
    {
        throw RuntimeBuilderFailure("invalid image dimensions");
    }

    return image;
}

template<>
std::shared_ptr<void> sgc::data::RuntimeBuilder<ImageResourceAsset>::Build(const ImageResourceAsset &asset, const RuntimeBuilderContext &context)
{
    auto image = std::make_shared<ImageResource>();

    if(!(image->LoadTexture(asset.data)))
    {
        throw RuntimeBuilderFailure("failed to load image");
    }

    auto imageSize = image->GetSize();

    if(imageSize.x <= 0 || imageSize.y <= 0) 
    {
        throw RuntimeBuilderFailure("invalid image dimensions");
    }

    return image;
}