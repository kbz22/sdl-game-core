#include "sgc/asset/chunkedtilestorageasset.hpp"
#include "sgc/data/chunkedtilestorage.hpp"
#include "sgc/data/runtimebuilder.hpp"

using sgc::data::ChunkedTileStorage, sgc::asset::ChunkedTileStorageAsset;

std::shared_ptr<void> sgc::data::RuntimeBuilder<ChunkedTileStorageAsset>::Build(const ChunkedTileStorageAsset& asset, const RuntimeBuilderContext&)
{
    auto chunkedTileStorage = std::make_shared<ChunkedTileStorage>();

    for(const auto& chunkAsset : asset.chunks) {
        chunkedTileStorage->SetChunkAt(chunkAsset.position, chunkAsset.chunk);
    }

    return chunkedTileStorage;
}