#include "Piece.h"

Piece::Piece()
{
}

Piece::~Piece()
{
    if (m_init.load())
    {
        if (!Deinit())
        {
            Debug_log("Piece Deinit failed");
            return;
        }
    }
    Debug_log("Piece destructure success");
}

bool Piece::Init(st_ChessInfo &info)
{
    m_info = info;
    Debug_log("path: %s, pos: (%d,%d), color: %s, type: %s",info.path.c_str(), 
    info.pos.x, info.pos.y, PrintColorEnumName(info.color).c_str(), info.type.c_str());

    if (m_init.load())
    {
        Debug_log("Piece has been inited");
        return false;
    }

    if (nullptr == info.path.c_str())
    {
        Debug_log("Piece::Init path is nullptr");
        return false;
    }

    m_page = std::make_shared<Page>();
    if (nullptr == m_page)
    {
        Debug_log("Piece::Init page is nullptr");
        return false;
    }

    if (!m_page->Init(info.path))
    {
        Debug_log("page init failed");
        return false;
    }
    
    m_init.store(true);
    return true;
}

bool Piece::Deinit()
{
    m_init.store(false);
    return true;
}

bool Piece::Move(st_Pos &pos)
{
    Clear();
    Display(pos);
    
    return true;
}

bool Piece::Clear()
{
    return true;
}

bool Piece::IsClear()
{
    return m_isclear.load();
}

bool Piece::Display(st_Pos &pos)
{
    if (nullptr == m_page)
    {
        Debug_log("Piece::Display page is nullptr");
        return false;
    }

    if (m_page->Open(pos))
        {
            m_isclear.store(false);
            m_info.pos = pos;
        } 
        else
        {
            Debug_log("Piece::Display open page failed");
            return false;
        }

    return false;
}

st_ChessInfo Piece::getInfo()
{
    return m_info;
}
