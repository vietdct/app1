#pragma once

#ifndef WM_EVENT_BUS_SIGNAL
#define WM_EVENT_BUS_SIGNAL (WM_USER + 100)
#endif


#include "core_pch.h"
#include <typeindex>
#include <wtypes.h>

//template <typename T>
//class Singleton {
//    public:
//        static T& Get() {
//            static T instance;
//            return instance;
//		}
//};


// The EventBus
class EventBus //: public Singleton<EventBus> 
{
public:
    static EventBus& Get() {
        static EventBus instance;
        return instance;
    }

    using SubscriptionId = size_t;

    void Unsubscribe(std::type_index type, SubscriptionId id) {
        if (id == 0) return;
        std::scoped_lock lock(m_mutex);
        auto& list = m_subscribers[type];
        std::erase_if(list,
                      [id](const HandlerInfo& info) { return info.id == id; });
    }

    // --- Template Publish ---
    template<typename T>
    void Publish(const T& payload = {}) {
        if (GetCurrentThreadId() != m_mainThreadId) {
            // Marshalling to UI Thread
            auto* wrapper = new PendingEvent();
            wrapper->typeIdx = typeid(T);
            wrapper->payload = std::make_shared<T>(payload); // Copy the event

            ::PostThreadMessage(m_mainThreadId, WM_EVENT_BUS_SIGNAL, reinterpret_cast<WPARAM>(wrapper), 0);
            return;
        }

        Dispatch(typeid(T), &payload);
    }

    void SetupMainThread(DWORD threadId) {
        m_mainThreadId = threadId;
    }

    void Dispatch(std::type_index idx, const void* payload) {
        std::scoped_lock lock(m_mutex);
        if (m_subscribers.contains(idx)) {
            for (auto& handler : m_subscribers[idx]) {
                handler.callback(payload);
            }
        }
    }

    // Internal wrapper for cross-thread delivery
    struct PendingEvent {
        std::type_index typeIdx = typeid(void);
        std::shared_ptr<void> payload;
    };

    class Receiver {
        struct Token {
            std::type_index type;
            size_t id;
			Token(std::type_index type, size_t id) : type(type), id(id){}
            
            ~Token() { EventBus::Get().Unsubscribe(type, id); }
        };
        std::vector<std::unique_ptr<Token>> tokens;

    public:
        template<typename T>
        void Listen(std::function<void(const T&)> handler) {
            size_t id = EventBus::Get().InternalSubscribe<T>(handler);
            tokens.push_back(std::make_unique<Token>( typeid(T), id ));
        }
        
        template<typename T, typename ClassName>
        void Listen(ClassName* instance,void (ClassName::*func)(const T&)) {
            auto handler = [instance, func](const T& ev) {
                (instance->*func)(ev);
            };
            Listen<T>(handler);
        }
        
        template<typename T, typename Func>
        void Listen(Func&& handler) {
            std::function<void(const T&)> f = std::forward<Func>(handler);
            size_t id = EventBus::Get().InternalSubscribe<T>(f);
            tokens.push_back(std::make_unique<Token>(typeid(T), id));
        }
    };

private:
    // --- Template Subscribe ---
    template<typename T>
    [[nodiscard]] SubscriptionId InternalSubscribe(std::function<void(const T&)> handler) {
        std::scoped_lock lock(m_mutex);
        SubscriptionId id = ++m_nextId;

        m_subscribers[typeid(T)].push_back({ id, [handler](const void* payload) {
            handler(*static_cast<const T*>(payload));
        } });

        return id;
    }

    EventBus() : m_mainThreadId(0) {}

    struct HandlerInfo {
        SubscriptionId id;
        std::function<void(const void*)> callback;
    };

    std::mutex m_mutex;
    std::map<std::type_index, std::vector<HandlerInfo>> m_subscribers;
    size_t m_nextId = 0;
    DWORD m_mainThreadId;

    friend LRESULT CALLBACK OnEventBusSignal(WPARAM wp, LPARAM lp);
};
