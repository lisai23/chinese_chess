#include "ChessBoard.h"
#include "Rules.h"

ChessBoard::ChessBoard()
{
}

ChessBoard::~ChessBoard()
{
    if (m_init.load())
    {
        if (!Deinit())
        {
            Debug_log("ChessBoard Deinit failed");
            return;
        }
    }
    Debug_log("ChessBoard destructure success");
}

bool ChessBoard::Init(st_ChessInfo &info)
{
    m_info = info;
    Debug_log("path: %s, pos: (%d,%d), player: %s, type: %s",info.path.c_str(), 
    info.pos.x, info.pos.y, PrintPlayerEnumName(info.player).c_str(), info.type.c_str());
    if (m_init.load())
    {
        Debug_log("ChessBoard has been inited");
        return false;
    }

    if (nullptr == info.path.c_str())
    {
        Debug_log("ChessBoard::Init path is nullptr");
        return false;
    }

    m_page = std::make_shared<Page>();
    if (nullptr == m_page)
    {
        Debug_log("ChessBoard::Init page is nullptr");
        return false;
    }

    if (!m_page->Init(info.path))
    {
        Debug_log("page init failed");
        return false;
    }
    m_page->RegistOnClickCallback([this](st_Pos pos) {this->OnClick(pos);});
    m_page->SetPageType(PageType::ChessBoardPage);
    
    m_init.store(true);
    return true;
}

bool ChessBoard::Deinit()
{
    m_init.store(false);
    return true;
}

bool ChessBoard::Clear()
{
    return true;
}

bool ChessBoard::IsClear()
{
    return m_isclear.load();
}

bool ChessBoard::Display(st_Pos &pos)
{
    if (this->IsClear())
    {
        if (nullptr == m_page)
        {
            Debug_log("ChessBoard::Display page is nullptr");
            return false;
        }

        if (m_page->Open(pos))
        {
            m_isclear.store(false);
            m_info.pos = pos;
        } 
        else
        {
            Debug_log("ChessBoard::Display open page failed");
            return false;
        }
    }

    return true;
}

st_ChessInfo &ChessBoard::getInfo()
{
    return m_info;
}

void ChessBoard::OnClick(st_Pos &pos)
{
    sRules.Step(std::shared_ptr<ChessBase>(this), pos);
}
