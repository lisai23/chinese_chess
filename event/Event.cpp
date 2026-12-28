#include "Event.h"
#include "log.h"

Event::Event(/* args */)
{
}

Event::~Event()
{
}

void Event::SetEventID(EventID id)
{
    m_id = id;
}

EventID Event::GetEventID()
{
    return m_id;
}

void Event::SetData(any data)
{
    m_data = data;
}

any Event::GetData()
{
    return m_data;
}

EventManager::EventManager(/* args */)
{
}

EventManager &EventManager::Instance()
{
    static EventManager instance;
    return instance;
}

EventManager::~EventManager()
{
    if (m_init.load())
    {
        if (!Deinit())
        {
            Debug_log("EventManager Deinit failed");
            return;
        }
    }
    Debug_log("EventManager destructure success");
}

bool EventManager::Init()
{

    return true;
}

bool EventManager::Deinit()
{
    m_init.store(false);
    return false;
}

void EventManager::PushEvent(std::shared_ptr<Event> event)
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_mutex.lock();
        m_eventList.push_back(event);
        m_mutex.unlock();
    }
        
    // notify condition_variable 
    m_cv.notify_one();
}

std::shared_ptr<Event> EventManager::PopEvent()
{
    std::shared_ptr<Event> event = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        event = m_eventList.front();
        m_eventList.pop_front();
    }
        
    return event;
}

bool EventManager::IsEmpty()
{
    std::unique_lock<std::mutex> lock(m_mutex);
    if (!m_eventList.empty())
    {
        return false;
    }
    else
    {
        /* wait for condition_variable */
        m_cv.wait(lock, [this] { return !m_eventList.empty(); });
    }
    
    return false;
}
