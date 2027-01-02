#include "Page.h"
#include "log.h"
#include "ImageBMP.h"
#include "ImagePNG.h"
#include "ScreenManager.h"

Page::Page(/* args */)
{
}

Page::~Page()
{
    if (m_init.load())
    {
        if (!Deinit())
        {
            Debug_log("Page Deinit failed");
            return;
        }
    }
    Debug_log("Page destructure success");
}

bool Page::Init(std::string &path)
{
    if (m_init.load())
    {
        Debug_log("Page has been inited");
        return false;
    }

    if (nullptr == path.c_str())
    {
        Debug_log("Page::Init path is nullptr");
        return false;
    }

    m_imagetype.store(ImageBase::ReadImageType(path));
    if (ImageType::UNKNOWN_TYPE == m_imagetype.load())
    {
        Debug_log("Page::Init read image type failed");
        return false;
    }
    
    // Debug_log("read image type: %s", ImageBase::PrintType(m_imagetype.load()).c_str());
    switch (m_imagetype.load())
    {
    case ImageType::BITMAP_TYPE: 
        m_image = std::make_shared<ImageBMP>();
        break;
    case ImageType::JPEG_TYPE: 
        break;
    case ImageType::PNG_TYPE: 
        m_image = std::make_shared<ImagePNG>();
        break;
    case ImageType::UNKNOWN_TYPE: 
    default:
        break;
    }

    if (nullptr == m_image)
    {
        Debug_log("Page::Init image is nullptr");
        return false;
    }
    
    Debug_log("Page::Init image path: %s", path.c_str());
    if (!m_image->LoadImage(path))
    {
        Debug_log("Page::Init image load failed");
        return false;
    }
    Debug_log("Page::Init image success");
    
    m_init.store(true);
    return true;
}

bool Page::Deinit()
{
    m_init.store(false);
    return true;
}

bool Page::IsOpen()
{
    return m_isopen.load();
}

bool Page::Open(st_Pos &pos)
{
    if (!m_init.load())
    {
        Debug_log("Page::Open page not init");
        return false;
    }

    if (m_isopen.load())
    {
       Debug_log("Page::Open page already open");
       return false;
    }

    if (nullptr == m_image)
    {
        Debug_log("Page::Open m_image is nullptr");
        return false;
    }
    
    if (ImageType::BITMAP_TYPE == m_imagetype.load())
    {
        if (!m_image->DrawImage())
        {
            Debug_log("Page::Open image draw failed");
            return false;
        }
    }
    if (ImageType::PNG_TYPE == m_imagetype.load())
    {
        if (!m_image->DrawImage())
        {
            Debug_log("Page::Open image draw failed");
            return false;
        }
    }
    else
    {
        Debug_log("Page::Open image type unknown");
        return false;
    }
    
    if (!sScreenManager.OnPageOpen(std::shared_ptr<Page>(this)))
    {
        Debug_log("Page::Open screen add page failed");
        return false;
    }

    m_isopen.store(true);
    return true;
}

bool Page::Close()
{
    m_isopen.store(false);
    return true;
}

void Page::OnClick(st_Pos &pos)
{
    Debug_log("current page is clicked");
    if (nullptr != m_onClickCallback)
    {
        //todo: 转成象棋坐标 象棋坐标包括：棋盘坐标和棋位坐标，棋盘坐标为0,0
        
        m_onClickCallback(pos);
    }
    
}

bool Page::IsPageClick(st_Pos &pos)
{
    return true;
}

void Page::RegistOnClickCallback(std::function<void(st_Pos &pos)> callback)
{
    m_onClickCallback = callback;
}

void Page::SetPageType(PageType type)
{
    m_pageType = type;
}

PageType Page::GetPageType()
{
    return m_pageType;
}

bool Page::FlashOn()
{
    return true;
}

bool Page::FlashOff()
{
    return true;
}
