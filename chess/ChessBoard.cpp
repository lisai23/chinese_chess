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
    ChessBase::Init(info);
    m_info = info;
    Debug_log("path: %s, pos: (%lld,%lld), player: %s, type: %s",info.path.c_str(), 
    info.pos.x, info.pos.y, PrintPlayerEnumName(info.player).data(), PrintChessName(info.id).c_str());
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
    m_chessPointMap.clear();
    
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

void ChessBoard::PutChess(std::shared_ptr<ChessBase> obj, st_Pos &pos)
{
    if (nullptr != obj)
    {
        st_ChessInfo info = obj->getInfo();
        if (m_chessPointMap.count(info.pos) > 0 && nullptr != m_chessPointMap[info.pos])
        {
            m_chessPointMap[info.pos] = nullptr;
        }
        m_chessPointMap[pos] = obj; 
    }
}

std::shared_ptr<ChessBase> ChessBoard::GetChessByPoint(st_Pos pos)
{
    std::shared_ptr<ChessBase> chess = nullptr;
    if (m_chessPointMap.count(pos) > 0)
    {
        chess = m_chessPointMap[pos];
    }
    
    return chess;
}
