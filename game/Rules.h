#ifndef RULES_H
#define RULES_H

#include <functional>
#include "ChessBase.h"
#include "Common.h"

enum StepDefine
{
    Step_SelectPiece,
    Step_MovePiece,
};

class Rules
{
public:
    ~Rules();
    static Rules &Instance();

    bool Init();
    bool Deinit();
    bool Start();
    void Step(std::shared_ptr<ChessBase> obj, st_Pos &pos);
    bool MovePiece(std::shared_ptr<ChessBase> obj, st_Pos &pos);

private:
    Rules(/* args */);
    void ChangePlayer();

    bool Shuai(std::shared_ptr<ChessBase> piece,st_Pos &des);
    bool Shi(std::shared_ptr<ChessBase> piece,st_Pos &des);
    bool Xiang(std::shared_ptr<ChessBase> piece,st_Pos &des);
    bool Ma(std::shared_ptr<ChessBase> piece,st_Pos &des);
    bool Ju(std::shared_ptr<ChessBase> piece,st_Pos &des);
    bool Pao(std::shared_ptr<ChessBase> piece,st_Pos &des);
    bool Bing(std::shared_ptr<ChessBase> piece,st_Pos &des);

    std::atomic<bool> m_init{false};
    std::shared_ptr<ChessBase> m_chessboard = nullptr;
    std::map<std::shared_ptr<ChessBase>, st_ChessInfo> m_chessMap;
    EPlayer m_currentPlayer = EPlayer::Red;
    StepDefine m_currentStep = StepDefine::Step_SelectPiece;
    std::shared_ptr<ChessBase> m_currentSelectPiece = nullptr;
    std::map<std::string,std::function<bool(std::shared_ptr<ChessBase>,st_Pos&)>> m_moveRules;
};

#define sRules Rules::Instance()
#endif