#include "sgc/asset/externalasset.hpp"
#include "sgc/asset/unknownasset.hpp"
#include "sgc/asset/databaseasset.hpp"
#include "sgc/asset/stringsasset.hpp"
#include "sgc/data/runtimebuilder.hpp"

using   sgc::data::RuntimeBuilder,
        sgc::asset::ExternalAsset,
        sgc::asset::UnknownAsset,
        sgc::asset::DatabaseAsset,
        sgc::asset::StringsAsset;

std::shared_ptr<void> RuntimeBuilder<ExternalAsset>::Build(const ExternalAsset &asset, const RuntimeBuilderContext &context)
{
    return nullptr;
}

std::shared_ptr<void> RuntimeBuilder<UnknownAsset>::Build(const UnknownAsset &asset, const RuntimeBuilderContext &context)
{
    return nullptr;
}

std::shared_ptr<void> RuntimeBuilder<DatabaseAsset>::Build(const DatabaseAsset &asset, const RuntimeBuilderContext &context)
{
    return nullptr;
}

std::shared_ptr<void> RuntimeBuilder<StringsAsset>::Build(const StringsAsset &asset, const RuntimeBuilderContext &context)
{
    return nullptr;
}