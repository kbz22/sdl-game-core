#pragma once

#include "sgc/data/asset.hpp"
#include "sgc/data/package.hpp"
#include "sgc/data/runtimebuilder.hpp"
#include "sgc/data/except.hpp"
#include "sgc/data/identifier.hpp"
#include <memory>
#include <format>
#include <any>

namespace sgc::data
{
    using ResourceId = Id<struct ResourceType>;

    class ResourceManager
    {
        private:            
            std::unordered_map<AssetId, ResourceId> m_assetLookup{};
            std::unordered_map<ResourceId, std::any> m_cache{};
            RuntimeBuilderContext m_context{this};

            ResourceId GetNextResourceId();
            ResourceId add(std::any resource);

        public:
            void SetRenderer(SDL_Renderer *renderer);
            void LoadAssets(Package &package);

            bool Contains(AssetId id) const;
            bool Contains(ResourceId id) const;

            template<class ResourceT>
            ResourceId AddResource(const std::shared_ptr<ResourceT> &asset)
            {
                return add(asset);
            }

            template<class AssetT>
            void AddRuntimeFromAsset(AssetId id, const std::shared_ptr<AssetT> &asset)
            {
                if(m_assetLookup.contains(id))
                {
                    auto msg = std::format("ResourceManager::AddRuntimeFromAsset: asset with id {} already present in cache", id);
                    throw CacheAssetAlreadyExists(msg);
                }

                try
                {
                    auto runtime = RuntimeBuilder<AssetT>::Build(*asset, m_context);
                    if(runtime != nullptr)
                    {                        
                        // m_cache[] = std::move(runtime);
                        m_assetLookup[id] = add(runtime);
                    }
                }
                catch(const RuntimeBuilderFailure& e)
                {
                    auto msg = std::format("ResourceManager::AddRuntimeFromAsset: asset with id {} failed to create - {}", id, e.what());
                    throw RuntimeCreationFailure(msg);
                }
            }
            
            std::shared_ptr<void> any_shared_cast(const std::any& a) const
            {
                if (auto* p = std::any_cast<std::shared_ptr<void>>(&a))
                {
                        return *p;
                }                
                return nullptr;
            }

            template<class RuntimeT>
            std::shared_ptr<RuntimeT> Get(ResourceId id) const 
            {
                if(!m_cache.contains(id))
                {
                    return nullptr;
                }
                
                auto any_pointer = any_shared_cast(m_cache.at(id));
                return std::static_pointer_cast<RuntimeT>(any_pointer);
            }
            
            template<class RuntimeT>
            std::shared_ptr<RuntimeT> Get(AssetId id) const 
            {
                if(!m_assetLookup.contains(id))
                {
                    return nullptr;
                }

                auto resourceId = m_assetLookup.at(id);
                
                return Get<RuntimeT>(resourceId);
            }
    };
}