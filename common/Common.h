#ifndef COMMON_H
#define COMMON_H

#include <memory>
#include <string>
#include <map>
#include <atomic>

struct st_Pos
{
    int64_t x;
    int64_t y;
};

enum Color
{
    Red,
    Black
};

inline std::string PrintColorEnumName(Color color)
{
    std::string ret = "Black";
    if (Color::Red == color)
    {
        ret = "Red";
    }
    return ret;
}

struct st_ChessInfo
{
    std::string path;
    st_Pos pos;
    Color color;
    std::string type;
};


#endif