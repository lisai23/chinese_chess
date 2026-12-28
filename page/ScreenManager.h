#ifndef SCREENMANAGER_H
#define SCREENMANAGER_H

#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/fb.h>
#include <linux/input.h>
#include <thread>
#include "Common.h"

class ScreenManager
{
public:
    static ScreenManager &Instance();
    ~ScreenManager();

    bool Init();
    bool Deinit();
    bool Start();

private:
    ScreenManager(/* args */);
    void BackPackScreen();
    void TouchThread();
    std::atomic<bool> m_init{false};
    std::atomic<int32_t> m_screenfd{0};
    std::atomic<int32_t> m_touchfd{0};
    uint32_t *m_screen = nullptr;
    std::thread m_thread;
};

#define sScreenManager ScreenManager::Instance()

#endif