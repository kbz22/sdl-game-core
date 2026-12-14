#include "sgc/asset/mapasset.hpp"
#include "sgc/data/serialization.hpp"
#include "sgc/data/runtimebuilder.hpp"
#include "sgc/data/map.hpp"
#include <stdexcept>
#include <memory>

using   sgc::asset::AssetSerializer, sgc::asset::AssetDeserializer, sgc::asset::MapAsset,
        sgc::asset::MapLayerAsset, sgc::data::BinaryWriter, sgc::data::BinaryReader,
        sgc::data::RuntimeBuilder, sgc::data::Map;

std::vector<uint8_t> AssetSerializer<MapAsset>::Serialize(const MapAsset &asset)
{
    sgc::data::BinaryWriter writer{};

    writer.Write(asset.tilesetId);
    writer.Write(asset.layers.size());

    for(const auto &layer : asset.layers) {
        writer.WriteString(layer.name);
        writer.Write(layer.tags.size());

        for(const auto &tagId : layer.tags) {
            writer.Write(tagId);
        }

        if(std::holds_alternative<ChunkedTileStorageAsset>(layer.tileStorage)) {
            auto &chunkedStorage = std::get<ChunkedTileStorageAsset>(layer.tileStorage);
            auto chunkedStorageBytes = AssetSerializer<ChunkedTileStorageAsset>::Serialize(
                chunkedStorage
            );
            writer.Write(static_cast<uint8_t>(0));
            writer.Write(chunkedStorageBytes.size());
            writer.buffer.insert(
                writer.buffer.end(),
                chunkedStorageBytes.begin(),
                chunkedStorageBytes.end()
            );
        } else {
            throw std::runtime_error("Unknown tile storage type");
        }        
    }    

    return std::move(writer.buffer);
}

MapAsset AssetDeserializer<MapAsset>::Deserialize(const std::vector<uint8_t>& bytes)
{
    BinaryReader reader{
        bytes.data(),
        0
    };

    MapAsset mapAsset;

    mapAsset.tilesetId = reader.Read<sgc::data::AssetId>();
    auto layerCount = reader.Read<size_t>();

    mapAsset.layers.resize(layerCount);
    for(size_t i = 0; i < layerCount; ++i) {
        size_t index = i; // obviously don't reverse the order in the library deserializer lmaoo
        mapAsset.layers[index].name = reader.ReadString();

        auto tagCount = reader.Read<size_t>();
        mapAsset.layers[index].tags.resize(tagCount);

        for(size_t j = 0; j < tagCount; ++j) {
            mapAsset.layers[index].tags[j] = reader.Read<sgc::data::LayerTagId>();
        }

        uint8_t tileStorageType = reader.Read<uint8_t>();

        switch(tileStorageType) {
            case 0: // ChunkedTileStorageAsset
            {
                auto tileStorageSize = reader.Read<size_t>();

                if(tileStorageSize == 0) continue;

                std::vector<uint8_t> tileStorageBytes(
                    bytes.begin() + reader.offset,
                    bytes.begin() + reader.offset + tileStorageSize
                );
                mapAsset.layers[index].tileStorage = AssetDeserializer<ChunkedTileStorageAsset>::Deserialize(
                    tileStorageBytes
                );
                reader.offset += tileStorageSize;
                break;
            }
            default:
                throw std::runtime_error("Unknown tile storage type");
        }
        
    }

    return mapAsset;
}

template<>
std::shared_ptr<void> sgc::data::RuntimeBuilder<MapAsset>::Build(const MapAsset &asset, const RuntimeBuilderContext &context)
{
    //! placeholder because I need an implementation
    //  the current Map implementation is not great I need to rethink that, probably make
    //  it similar to the drawable layers. Perhaphs it's the layers that should be build here?
    return nullptr;
}