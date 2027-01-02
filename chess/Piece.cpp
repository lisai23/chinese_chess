#include "Piece.h"
#include "Rules.h"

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
    Debug_log("path: %s, pos: (%lld,%lld), player: %s, type: %s",info.path.c_str(), 
    info.pos.x, info.pos.y, PrintPlayerEnumName(info.player).data(), PrintChessName(info.id).c_str());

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
    m_page->RegistOnClickCallback([this](st_Pos pos) {this->OnClick(pos);});
    m_page->SetPageType(PageType::PiecePage);
    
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
    if (!m_page->FlashOff())
    {
        Debug_log("Piece::Move page cancle flash failed");
        return false;
    }

    if (!Clear())
    {
        Debug_log("Piece::Move Clear Piece failed");
        return false;
    }
    
    if (!Display(pos))
    {
        Debug_log("Piece::Move Display Piece failed");
        return false;
    }
    
    return true;
}

bool Piece::Clear()
{
    if (nullptr == m_page)
    {
        Debug_log("Piece::Clear page is nullptr");
        return false;
    }

    if (m_isclear.load())
    {
        Debug_log("Piece::Clear this piece has waready be cleared");
        return false;
    }
    
    if (m_page->Close())
    {
        m_isclear.store(true);
    } 
    else
    {
        Debug_log("Piece::Clear Close page failed");
        return false;
    }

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

    //todo: 转换成显示坐标再调用open


    if (m_page->Open(pos)) //此处传入的是显示坐标
    {
        m_isclear.store(false);
        m_info.pos = pos;  //此处保存的是象棋坐标
    } 
    else
    {
        Debug_log("Piece::Display open page failed");
        return false;
    }

    return true;
}

st_ChessInfo &Piece::getInfo()
{
    return m_info;
}

void Piece::OnClick(st_Pos &pos)
{
    sRules.Step(std::shared_ptr<ChessBase>(this), pos);
}

void Piece::Select()
{
    if (nullptr == m_page)
    {
        Debug_log("Piece::Select page is nullptr");
    }
    
    if (!m_page->FlashOn())
    {
        Debug_log("Piece::Select page flash failed");
    }
    
}

void Piece::Unselect()
{
    if (nullptr == m_page)
    {
        Debug_log("Piece::Select page is nullptr");
    }
    
    if (!m_page->FlashOff())
    {
        Debug_log("Piece::Select page cancle flash failed");
    }
}

bool Piece::Eat(std::shared_ptr<ChessBase> obj)
{
    if (nullptr != obj)
    {
        obj->Clear();
        Move(obj->getInfo().pos);
    }
    
    return true;
}
