#pragma once

#include "sgc/data/asset.hpp"
#include "sgc/data/package.hpp"
#include "sgc/data/runtimebuilder.hpp"
#include "sgc/data/except.hpp"
#include <memory>
#include <format>
#include <any>

namespace sgc::data
{
    class ResourceManager
    {
        private:
            std::unordered_map<AssetId, std::any> m_cache{};
            RuntimeBuilderContext m_context{this};

        public:
            void SetRenderer(SDL_Renderer *renderer);
            void LoadAssets(Package &package);

            template<class AssetT>
            void AddRuntimeFromAsset(AssetId id, const AssetT &asset)
            {
                if(m_cache.contains(id))
                {
                    auto msg = std::format("ResourceManager::AddRuntimeFromAsset: asset with id {} already present in cache", id);
                    throw CacheAssetAlreadyExists(msg);
                }

                try
                {
                    auto runtime = RuntimeBuilder<AssetT>::Build(asset, m_context);
                    if(runtime != nullptr)
                    {
                        m_cache[id] = std::move(runtime);
                    }
                }
                catch(const RuntimeBuilderFailure& e)
                {
                    auto msg = std::format("ResourceManager::AddRuntimeFromAsset: asset with id {} failed to create - {}", id, e.what());
                    throw RuntimeCreationFailure(msg);
                }
            }

            template<class T>
            std::shared_ptr<T> any_shared_cast(const std::any& a) const
            {
                if (auto* p = std::any_cast<std::shared_ptr<T>>(&a))
                {
                        return *p;
                }                
                return nullptr;
            }
            
            template<class RuntimeT>
            std::shared_ptr<RuntimeT> Get(AssetId id) const 
            {
                if(m_cache.contains(id))
                {
                    return nullptr;
                }
                
                return any_shared_cast<RuntimeT>(m_cache.at(id));
            }
    };
}