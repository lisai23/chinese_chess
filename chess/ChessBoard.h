#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include <string>
#include <map>
#include "ChessBase.h"

class ChessBoard : public ChessBase
{
public:
    ChessBoard();
    ~ChessBoard();

    bool Init(st_ChessInfo &info) override;
    bool Deinit() override;
    bool Clear() override;
    bool IsClear() override;
    bool Display(st_Pos &pos);
    st_ChessInfo &getInfo() override;
    void OnClick(st_Pos &pos) override;
    void PutChess(std::shared_ptr<ChessBase> obj, st_Pos &pos) override;
    std::shared_ptr<ChessBase> GetChessByPoint(st_Pos pos) override;

private:
    std::atomic<bool> m_init{false}; 
    std::shared_ptr<Page> m_page;
    std::atomic<bool>  m_isclear{true};
    st_ChessInfo m_info;
    std::map<st_Pos,std::shared_ptr<ChessBase>> m_chessPointMap;
};


#endif