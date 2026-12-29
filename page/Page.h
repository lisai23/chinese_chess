#ifndef PAGE_H
#define PAGE_H

#include <string>
#include <atomic>
#include <functional>
#include "ImageBase.h"
#include "Common.h"

enum PageType
{
    ChessBoardPage,
    PiecePage
};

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
    void OnClick(st_Pos &pos); 
    bool IsPageClick(st_Pos &pos);
    void RegistOnClickCallback(std::function<void(st_Pos &pos)> callback);
    void SetPageType(PageType type);
    PageType GetPageType();
    bool FlashOn();
    bool FlashOff();

private:
    std::atomic<bool> m_init{false}; 
    std::shared_ptr<ImageBase> m_image;
    std::atomic<bool> m_isopen{false};
    std::atomic<int64_t> m_imagetype{ImageType::UNKNOWN_TYPE};
    std::function<void(st_Pos &pos)> m_onClickCallback = nullptr;
    PageType m_pageType;
};

#endif