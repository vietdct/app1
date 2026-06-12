#include "core_pch.h"
#include "Brand.h"

#include "Controller/EventWrappers/DefinedEvent.h"
#include "core/EventBus.h"

namespace PrinterHub::Core
{
    BrandName BrandManager::operator[](size_t index) const
    {
        if (index >= m_brands.size())
        {
            LOG_INFO("Brand index out of range: " + std::to_string(index));
            return "OTHER";
        }
        
        auto it = m_brands.begin();
        std::advance(it, index);
        return *it;
    }

    bool BrandManager::Add(const std::string& brandName)
    {
        return m_brands.insert(brandName).second;
    }

    void BrandManager::Load()
    {
        Add("HP");
        Add("CANON");
        Add("EPSON");
        Add("OTHER");
    }

    const std::set<std::string>& BrandManager::GetBrands() const
    {
        return m_brands;
    }

    bool BrandManager::IsBrandExist(const std::string& brandName) const
    {
        return m_brands.contains(brandName);
    }

    size_t BrandManager::Size() const
    {
        return m_brands.size();
    }

    void BrandManager::TryAdd(const std::string& brand)
    {
        if (!IsBrandExist(brand))
        {
            Add(brand);
            EventBus::Get().Publish<UnSaveChangedEvent>();
        }
    }
}
