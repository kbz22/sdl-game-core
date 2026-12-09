#include "sgc/data/resourcemanager.hpp"
#include "sgc/data/assetdispatch.hpp"
#include "sgc/asset/assetdeserializer.hpp"

using sgc::data::ResourceManager, sgc::data::ResourceId;
using namespace sgc::asset;

void ResourceManager::SetRenderer(SDL_Renderer *renderer)
{
    m_context.renderer = renderer;
}

ResourceId ResourceManager::GetNextResourceId()
{
    static uint64_t nextResourceId = 0;
    return static_cast<ResourceId>(nextResourceId++);
}

ResourceId ResourceManager::add(std::any resource)
{
    auto id = GetNextResourceId();
    m_cache[id] = resource;
    return id;
}

bool ResourceManager::Contains(ResourceId id) const
{
    return m_cache.contains(id);
}

bool ResourceManager::Contains(AssetId id) const
{
    if(!m_assetLookup.contains(id))
    {
        return false;
    }

    return m_cache.contains(m_assetLookup.at(id));
}

void ResourceManager::LoadAssets(Package &package)
{
    for(auto &[assetId, entry] : package)
    {
        /* AssetDispatch(entry.type, [&](auto tag)
        {
            using AssetT = typename decltype(tag)::type;
            
            auto asset = std::make_shared<AssetT>(AssetDeserializer<AssetT>::Deserialize(package.ReadAssetData(assetId)));
            this->AddRuntimeFromAsset(assetId, asset);
        }); */
    }
}
