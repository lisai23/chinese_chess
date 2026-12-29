#ifndef COMMON_H
#define COMMON_H

#include <memory>
#include <string>
#include <map>
#include <atomic>

//坐标分为显示坐标、点击坐标和象棋坐标
struct st_Pos
{
    int64_t x;
    int64_t y;
};

enum EPlayer
{
    Red,
    Black
};

inline std::string PrintPlayerEnumName(EPlayer player)
{
    std::string ret = "Black";
    if (EPlayer::Red == player)
    {
        ret = "Red";
    }
    return ret;
}

struct st_ChessInfo
{
    std::string path;
    st_Pos pos;
    EPlayer player;
    std::string type;
};


#endif