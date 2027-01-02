#ifndef SCREENMANAGER_H
#define SCREENMANAGER_H

#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/fb.h>
#include <linux/input.h>
#include <thread>
#include <vector>
#include "Common.h"
#include "Page.h"

#define SCREEN_MAX_X 		1024
#define SCREEN_MAX_Y 		600

class ScreenManager
{
public:
    static ScreenManager &Instance();
    ~ScreenManager();

    bool Init();
    bool Deinit();
    bool Start();
    void OnClick(st_Pos &pos);
    bool OnPageOpen(std::shared_ptr<Page> page);

private:
    ScreenManager(/* args */);
    void BackPackScreen();
    void TouchThread();
    std::atomic<bool> m_init{false};
    std::atomic<int32_t> m_screenfd{0};
    std::atomic<int32_t> m_touchfd{0};
    uint32_t *m_screen = nullptr;
    std::thread m_thread;
    std::vector<std::shared_ptr<Page>> m_pageVector;
    std::shared_ptr<Page> m_chessboardpage = nullptr;
};

#define sScreenManager ScreenManager::Instance()

#endif