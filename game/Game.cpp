#include "Game.h"
#include "log.h"
#include "ScreenManager.h"
#include "Event.h"
#include "Rules.h"

Game::Game(/* args */)
{
}

Game &Game::Instance()
{
    static Game instance;
    return instance;
}

bool Game::Init()
{
    Debug_log("Game::Init start");

    if (!sScreenManager.Init())
    {
        Debug_log("ScreenManager Init Failed");
        return false;
    }

    if (!sRules.Init())
    {
        Debug_log("Rules Init Failed");
        return false;
    }

    m_init.store(true);

    Debug_log("Game::Init end");
    return true;
}

bool Game::Deinit()
{
    m_init.store(false);
    return true;
}

bool Game::Start()
{
    if (!sScreenManager.Start())
    {
        Debug_log("ScreenManager Start Failed");
        return false;
    }
    
    // if (!sRules.Start())
    // {
    //     Debug_log("Rules Start Failed");
    //     return false;
    // }
    Debug_log("game not start");
    m_run.store(true);

    return true;
}

int32_t Game::Run()
{
    while (m_run.load())
    {
        if (!sEventManager.IsEmpty())  //如果队列为空，阻塞在这里
        {
            std::shared_ptr<Event> e = sEventManager.PopEvent();
            if (nullptr != e)
            {
                switch (e->GetEventID())
                {
                case EventID::E_TouchEvent:
                    HandleTouchEvent(e->GetData().cast<st_Pos>());
                    break;
                
                default:
                    Debug_log("unknown event id: %d", e->GetEventID());
                    break;
                }
            }
        }
        else
        {
            Debug_log("event list empty and not wait for new event !!!");
        }
    }
    
    return 0;
}

void Game::HandleTouchEvent(st_Pos pos)
{
    Debug_log("touch pos x: %lld, y: %lld", pos.x, pos.y);
    //todo: 转换成显示坐标

    sScreenManager.OnClick(pos);
}

Game::~Game()
{
    if (m_init.load())
    {
        if (!Deinit())
        {
            Debug_log("Game Deinit failed");
            return;
        }
    }
    Debug_log("Game destructure success");
}