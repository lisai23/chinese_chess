#ifndef PAGE_H
#define PAGE_H

#include <string>
#include <atomic>
#include "ImageBase.h"
#include "Common.h"

class Page
{
public:
    Page(/* args */);
    ~Page();

    bool Init(std::string &path);
    bool Deinit();
    bool IsOpen();
    bool Open(st_Pos &pos);
    bool Close();

private:
    std::atomic<bool> m_init{false}; 
    std::shared_ptr<ImageBase> m_image;
    std::atomic<bool> m_isopen{false};
};

#endif