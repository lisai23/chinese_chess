#ifndef EVENT_H
#define EVENT_H

#include <list>
#include <condition_variable>
#include <mutex>
#include <memory>
#include <atomic>
#include "any.h"

enum EventID
{
    E_TouchEvent,
};

class Event
{
public:
    Event(/* args */);
    ~Event();

    void SetEventID(EventID id);
    EventID GetEventID();
    void SetData(any data);
    any GetData();

private:
    EventID m_id;
    any m_data;
};

class EventManager
{
public:
    static EventManager &Instance();
    ~EventManager();

    bool Init();
    bool Deinit();
    void PushEvent(std::shared_ptr<Event> event);
    std::shared_ptr<Event> PopEvent();
    bool IsEmpty();

private:
    EventManager(/* args */);

    std::list<std::shared_ptr<Event>> m_eventList;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    std::atomic<bool> m_init{false};
};

#define sEventManager EventManager::Instance()

#endif