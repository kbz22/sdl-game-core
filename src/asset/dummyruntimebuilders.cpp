#include "sgc/asset/externalasset.hpp"
#include "sgc/asset/unknownasset.hpp"
#include "sgc/data/runtimebuilder.hpp"

using sgc::data::RuntimeBuilder, sgc::asset::ExternalAsset, sgc::asset::UnknownAsset;

std::shared_ptr<void> RuntimeBuilder<ExternalAsset>::Build(const ExternalAsset &asset, const RuntimeBuilderContext &context)
{
    return nullptr;
}

std::shared_ptr<void> RuntimeBuilder<UnknownAsset>::Build(const UnknownAsset &asset, const RuntimeBuilderContext &context)
{
    return nullptr;
}