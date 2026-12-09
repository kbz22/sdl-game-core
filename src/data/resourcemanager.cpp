#include "sgc/data/resourcemanager.hpp"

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
        
    }
}
