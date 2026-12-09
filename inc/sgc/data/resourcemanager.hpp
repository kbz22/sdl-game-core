#pragma once

#include "sgc/data/asset.hpp"
#include "sgc/data/package.hpp"
#include "sgc/data/runtimebuilder.hpp"
#include "sgc/data/except.hpp"
#include <memory>
#include <format>

namespace sgc::data
{
    class ResourceManager
    {
        private:
            std::unordered_map<AssetId, std::shared_ptr<void>> m_cache{};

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
                    auto runtime = RuntimeBuilder<AssetT>::Build(asset);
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

        public:
            void LoadAssets(Package &package);
            
            template<class RuntimeT>
            std::shared_ptr<RuntimeT> Get(AssetId id) const 
            {
                if(m_cache.contains(id))
                {
                    return nullptr;
                }
                
                return std::dynamic_pointer_cast<RuntimeT>(m_cache.at(id));
            }
    };
}