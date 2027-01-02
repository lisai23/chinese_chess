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
    bool MoveRules(std::shared_ptr<ChessBase> obj, st_Pos &pos);

private:
    Rules(/* args */);
    void ChangePlayer();

    //不能斜着走，只能走直线：車、炮、兵、卒、帅、将
    bool Rule1(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //只能一步一步走，单次不能走多步：兵、卒、帅、将、士
    bool Rule2(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //不能走出九宫格：帅、将、士
    bool Rule3(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //只能斜着走：士
    bool Rule4(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //只能走田：相
    bool Rule5(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //相眼被塞：相
    bool Rule6(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //不能过河：相
    bool Rule7(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //只能走日：马
    bool Rule8(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //马腿被别：马
    bool Rule9(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //走直线且中间不能有棋子：車
    bool Rule10(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //走直线且中间有且仅有一个棋子：炮
    bool Rule11(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //不能后退：兵、卒
    bool Rule12(std::shared_ptr<ChessBase> piece,st_Pos &pos);
    //未过河不能横着走：并、卒
    bool Rule13(std::shared_ptr<ChessBase> piece,st_Pos &pos);

    std::atomic<bool> m_init{false};
    std::shared_ptr<ChessBase> m_chessboard = nullptr;
    std::map<std::shared_ptr<ChessBase>, st_ChessInfo> m_chessMap;
    EPlayer m_currentPlayer = EPlayer::Red;
    StepDefine m_currentStep = StepDefine::Step_SelectPiece;
    std::shared_ptr<ChessBase> m_currentSelectPiece = nullptr;
    std::map<RuleID,std::function<bool(std::shared_ptr<ChessBase>,st_Pos&)>> m_moveRules;
};

#define sRules Rules::Instance()
#endif