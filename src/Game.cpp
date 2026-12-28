#include "Game.h"
#include "log.h"
#include "Piece.h"
#include "ChessBoard.h"
#include "ScreenManager.h"
#include "Event.h"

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

    m_chessMap[std::make_shared<Piece>()] = {"shuai.png", {0,0}, Color::Red, "Shuai"};
    m_chessMap[std::make_shared<Piece>()] = {"shi_r.png", {0,0}, Color::Red, "Shi_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"shi_r.png", {0,0}, Color::Red, "Shi_r_2"};
    m_chessMap[std::make_shared<Piece>()] = {"xiang_r.png", {0,0}, Color::Red, "Xiang_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"xiang_r.png", {0,0}, Color::Red, "Xiang_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ma_r.png", {0,0}, Color::Red, "Ma_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ma_r.png", {0,0}, Color::Red, "Ma_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ju_r.png", {0,0}, Color::Red, "Ju_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ju_r.png", {0,0}, Color::Red, "Ju_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"pao_r.png", {0,0}, Color::Red, "Pao_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"pao_r.png", {0,0}, Color::Red, "Pao_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, Color::Red, "Bing_1"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, Color::Red, "Bing_2"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, Color::Red, "Bing_3"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, Color::Red, "Bing_4"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, Color::Red, "Bing_5"};

    m_chessMap[std::make_shared<Piece>()] = {"jiang.png", {0,0}, Color::Black, "Jiang"};
    m_chessMap[std::make_shared<Piece>()] = {"shi_b.png", {0,0}, Color::Black, "Shi_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"shi_b.png", {0,0}, Color::Black, "Shi_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"xiang_b.png", {0,0}, Color::Black, "Xiang_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"xiang_b.png", {0,0}, Color::Black, "Xiang_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"ma_b.png", {0,0}, Color::Black, "Ma_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ma_b.png", {0,0}, Color::Black, "Ma_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"ju_b.png", {0,0}, Color::Black, "Ju_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ju_b.png", {0,0}, Color::Black, "Ju_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"pao_b.png", {0,0}, Color::Black, "Pao_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"pao_b.png", {0,0}, Color::Black, "Pao_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, Color::Black, "Zu_1"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, Color::Black, "Zu_2"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, Color::Black, "Zu_3"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, Color::Black, "Zu_4"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, Color::Black, "Zu_5"};

    m_chessboard = std::make_shared<ChessBoard>();
    
    if (nullptr != m_chessboard)
    {
        st_ChessInfo info;
        info.path = "ChessBoard.bmp";
        info.pos = {0,0};
        info.type = "ChessBoard";
        m_chessboard->Init(info);
    }

    for (auto it : m_chessMap)
    {
        if (nullptr != it.first)
        {
            if (!it.first->Init(it.second))
            {
                Debug_log("init piece failed: %s", it.second.path.c_str());
            }
        }
    }
    
    if (sScreenManager.Init())
    {
        Debug_log("ScreenManager Init Failed");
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
    st_Pos pos = {0,0};
    m_chessboard->Display(pos);
    for (auto it : m_chessMap)
    {
        if (nullptr != it.first)
        {
            it.first->Clear();
            it.first->Display(it.second.pos);
        }
    }
    
    sScreenManager.Start();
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
    Debug_log("touch pos x: %d, y: %d", pos.x, pos.y);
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