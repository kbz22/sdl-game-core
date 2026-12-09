#include "sgc/data/resourcemanager.hpp"
#include "sgc/data/assetdispatch.hpp"

using sgc::data::ResourceManager;
using namespace sgc::asset;

void ResourceManager::SetRenderer(SDL_Renderer *renderer)
{
    m_context.renderer = renderer;
}

void ResourceManager::LoadAssets(Package &package)
{
    for(auto &[assetId, entry] : package)
    {
        AssetDispatch(entry.type, [&](auto tag)
        {
            using AssetT = typename decltype(tag)::type;
            
            auto asset = AssetDeserializer<AssetT>::Deserialize(package.ReadAssetData(assetId));
            this->AddRuntimeFromAsset(assetId, asset);
        });
    }
}
