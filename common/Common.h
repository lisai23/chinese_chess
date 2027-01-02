#ifndef COMMON_H
#define COMMON_H

#include <memory>
#include <string>
#include <map>
#include <atomic>
#include <vector>
#include <iostream>
#include "log.h"

//坐标分为显示坐标、点击坐标和象棋坐标
struct st_Pos
{
    int64_t x;
    int64_t y;

    bool operator<(const st_Pos& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

enum EPlayer
{
    Red,
    Black
};

inline std::string &PrintPlayerEnumName(EPlayer &player)
{
    static std::string ret = "Black";
    if (EPlayer::Red == player)
    {
        ret = "Red";
    }
    return ret;
}

enum ChessID
{
    ChessID_ChessBoard,
    ChessID_Shuai,
    ChessID_Jiang,
    ChessID_Shi,
    ChessID_Xiang,
    ChessID_Ma,
    ChessID_Ju,
    ChessID_Pao,
    ChessID_Bing,
    ChessID_Zu,
};

inline std::string &PrintChessName(ChessID &chess)
{
    static std::string ret = "Unknown Chess";
    switch (chess)
    {
    case ChessID::ChessID_ChessBoard:
        ret = "棋盘";
        break;
    case ChessID::ChessID_Shuai:
        ret = "帅";
        break;
    case ChessID::ChessID_Jiang:
        ret = "将";
        break;
    case ChessID::ChessID_Shi:
        ret = "士";
        break;
    case ChessID::ChessID_Xiang:
        ret = "相";
        break;
    case ChessID::ChessID_Ma:
        ret = "马";
        break;
    case ChessID::ChessID_Ju:
        ret = "車";
        break;
    case ChessID::ChessID_Pao:
        ret = "炮";
        break;
    case ChessID::ChessID_Bing:
        ret = "兵";
        break;
    case ChessID::ChessID_Zu:
        ret = "卒";
        break;
    
    default:
        break;
    }
    return ret;
}

enum RuleID
{
    RuleID_1,//不能斜着走，只能走直线：車、炮、兵、卒、帅、将
    RuleID_2,//只能一步一步走，单次不能走多步：兵、卒、帅、将、士
    RuleID_3,//不能走出九宫格：帅、将、士
    RuleID_4,//只能斜着走：士
    RuleID_5,//只能走田：相
    RuleID_6,//相眼被塞：相
    RuleID_7,//不能过河：相
    RuleID_8,//只能走日：马
    RuleID_9,//马腿被别：马
    RuleID_10,//走直线且中间不能有棋子：車
    RuleID_11,//走直线且中间有且仅有一个棋子：炮
    RuleID_12,//不能后退：兵、卒
    RuleID_13,//未过河不能横着走：并、卒
};

struct st_ChessInfo
{
    ChessID id;
    std::string path;
    st_Pos pos;
    EPlayer player;
    std::vector<RuleID> ruls;
};

#endif