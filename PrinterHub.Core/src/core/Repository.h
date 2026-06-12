#pragma once

#include "core_pch.h"
#include "Utils.h"
#include "domain/Printer/Printer.h"
#include "worker/AsyncTask.h"

namespace PrinterHub :: Core
{
    //, typename = std::enable_if_t<std::is_base_of_v<IBaseEntity, T>>>
    template <typename T>
    struct is_shared_ptr : std::false_type
    {
    };

    template <typename T>
    struct is_shared_ptr<std::shared_ptr<T>> : std::true_type
    {
    };

    template <typename T>
    struct underlying_type
    {
        using type = std::decay_t<T>;
    };

    template <typename T>
    struct underlying_type<std::shared_ptr<T>>
    {
        using type = underlying_type<T>::type;
    };

    template <typename T>
    struct underlying_type<T*>
    {
        using type = underlying_type<T>::type;
    };

    template <typename T>
    using underlying_type_t = underlying_type<T>::type;

    template <typename U>
    static std::string GetItemId(const U& item)
    {
        if constexpr (std::is_pointer_v<U> || is_shared_ptr<U>::value)
        {
            return item->GetId();
        }
        else
        {
            return item.GetId();
        }
    }

    template <typename T>
    class Repository
    {
    private:
        mutable std::mutex m_mutex;
        using BaseType = underlying_type_t<T>;

        static_assert(
            std::is_base_of_v<IBaseEntity, BaseType>,
            "T must be IBaseEntity/derived class OR shared_ptr of IBaseEntity/derived class"
        );

        std::vector<T> m_items;
        std::unordered_map<std::string, T> m_itemsMap;

        void InternalSyncMap()
        {
            m_itemsMap.clear();
            for (const auto& item : m_items)
            {
                m_itemsMap[GetItemId(item)] = item;
            }
        }

    public:
        Repository() = default;
        Repository(const Repository& other)
        {
            std::lock_guard<std::mutex> lock(other.m_mutex);
            m_items = other.m_items;
            m_itemsMap = other.m_itemsMap;
        }
        
        Repository operator=(const Repository& other)
        {
            std::lock_guard<std::mutex> lock(other.m_mutex);
            m_items = other.m_items;
            m_itemsMap = other.m_itemsMap;
            return *this;
        }
        
        void AddRange(const std::vector<T>& items)
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_items.insert(m_items.end(), items.begin(), items.end());
            InternalSyncMap();
        }

        void Add(const T& item)
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_items.push_back(item);
            m_itemsMap[GetItemId(item)] = item;
        }

        const std::vector<T>& GetAll() const
        {
            return m_items;
        }

		const T& GetAt(size_t index) const
		{
			std::lock_guard<std::mutex> lock(m_mutex);
			if (index >= m_items.size())
			{
				return nullptr; 
			}
			return m_items[index];
		}

        void Remove(const std::string& id)
        {
            m_itemsMap.erase(id);
            std::erase_if(m_items, [id](const auto& printer) { return GetItemId(printer) == id; });
        }

        size_t Size() const { return m_items.size(); }

        T FindById(const std::string& id) const
        {
            std::lock_guard<std::mutex> lock(m_mutex);

            auto it = m_itemsMap.find(id);
            if (it != m_itemsMap.end())
            {
                return it->second;
            }
            return nullptr;
        }

        std::vector<T> Filter(const std::function<bool(const T&)>& function) const
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            std::vector<T> result;
            for (const auto& printer : m_items)
            {
                if (function(printer))
                {
                    result.push_back(printer);
                }
            }
            return result;
        }

        void Save(const std::string& path ,
            const std::shared_ptr<IFileFormatter<BaseType>>& formatter,
            std::function<void(bool)> onFinish = nullptr
            ) const
        {
            std::vector<T> itemsCopy;
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                itemsCopy = m_items; // copy
            }

            auto task = [itemsCopy = std::move(itemsCopy), path, formatter, onFinish]() mutable {
                bool success = FileWriter<BaseType>::Save(path, itemsCopy, formatter);
                if (onFinish) onFinish(success);
            };

            AsyncTask::Run(std::move(task));
        }

        bool isContainId(const std::string& id) const {
            return m_itemsMap.find(id) != m_itemsMap.end();
        }

        void ReplaceAll(std::vector<T>&& items)
        {
            std::scoped_lock lock(m_mutex);
            m_items = std::move(items);
            InternalSyncMap();
        }

        int IndexOf(const std::function<bool(const std::shared_ptr<Printer>&)>& function) const;
        T& operator[](const std::string& id) { return m_itemsMap[id]; }
    };

    template <typename T>
    int Repository<T>::IndexOf(const std::function<bool(const std::shared_ptr<Printer>&)>& function) const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        for (int i = 0; i < m_items.size(); i++)
        {
            if (function(m_items[i]))
            {
                return i;
            }
        }
        return -1;
    }
}
