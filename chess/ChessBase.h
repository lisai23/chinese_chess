#ifndef CHESSBASE_H
#define CHESSBASE_H

#include <string>
#include <atomic>
#include <map>
#include "Common.h"
#include "log.h"
#include "Page.h"

class ChessBase
{
public:
    ChessBase(/* args */){}
    ~ChessBase(){}

    virtual bool Init(st_ChessInfo &info){}
    virtual bool Deinit(){}
    virtual bool Move(st_Pos &pos){}
    virtual bool Clear(){}
    virtual bool IsClear(){}
    virtual bool Display(st_Pos &pos){}
    virtual st_ChessInfo &getInfo(){}
    virtual void OnClick(st_Pos &pos){}
    virtual void Select(){}
    virtual void Unselect(){}
    virtual bool Eat(std::shared_ptr<ChessBase> obj){}
    virtual void PutChess(std::shared_ptr<ChessBase> obj, st_Pos &pos){}
    virtual std::shared_ptr<ChessBase> GetChessByPoint(st_Pos pos){}
};


#endif