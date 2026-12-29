#ifndef PIECE_H
#define PIECE_H

#include "ChessBase.h"

class Piece : public ChessBase
{
public:
    Piece();
    ~Piece();

    bool Init(st_ChessInfo &info) override;
    bool Deinit() override;
    bool Move(st_Pos &pos) override;
    bool Clear() override;
    bool IsClear() override;
    bool Display(st_Pos &pos);
    st_ChessInfo &getInfo() override;
    void OnClick(st_Pos &pos) override;
    void Select() override;
    void Unselect() override;
    bool Eat(std::shared_ptr<ChessBase> obj) override;

private:
    std::atomic<bool> m_init{false}; 
    std::shared_ptr<Page> m_page;
    std::atomic<bool>  m_isclear{true};
    st_ChessInfo m_info;
};

#endif
