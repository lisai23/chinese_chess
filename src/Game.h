#ifndef GAME_H
#define GAME_H

#include <map>
#include "ChessBase.h"
#include "Common.h"

class Game
{
public:
    static Game &Instance();
    ~Game();

    bool Init();
    bool Deinit();
    bool Start();
    int32_t Run();
    void HandleTouchEvent(st_Pos pos);

private:
    Game(/* args */);

    std::shared_ptr<ChessBase> m_chessboard;
    std::map<std::shared_ptr<ChessBase>, st_ChessInfo> m_chessMap;
    std::atomic<bool> m_touchThreadStart{false};
    std::atomic<bool> m_run{false};
    std::atomic<bool> m_init{false};
};

#define sGame Game::Instance()

#endif