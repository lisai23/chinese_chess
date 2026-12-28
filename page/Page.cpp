#include "Page.h"
#include "log.h"
#include "ImageBMP.h"
#include "ImagePNG.h"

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

    int64_t imagetype = ImageBase::ReadImageType(path);
    if (ImageType::UNKNOWN_TYPE == imagetype)
    {
        Debug_log("Page::Init read image type failed");
        return false;
    }
    
    Debug_log("read image type: %s", ImageBase::PrintType(imagetype).c_str());
    switch (imagetype)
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
    m_isopen.store(true);
    return true;
}

bool Page::Close()
{
    m_isopen.store(false);
    return true;
}
