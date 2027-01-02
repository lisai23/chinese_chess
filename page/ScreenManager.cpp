#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include "ScreenManager.h"
#include "log.h"
#include "Event.h"

ScreenManager::ScreenManager(/* args */)
{
}

void ScreenManager::BackPackScreen()
{

}

ScreenManager &ScreenManager::Instance()
{
    static ScreenManager instance;
    return instance;
}

ScreenManager::~ScreenManager()
{
    if (m_init.load())
    {
        if (!Deinit())
        {
            Debug_log("ScreenManager Deinit failed");
            return;
        }
    }
    Debug_log("ScreenManager destructure success");
}

bool ScreenManager::Init()
{
    if (m_init.load())
    {
        Debug_log("ScreenManager has already inited");
        return true;
    }

    BackPackScreen();


    // m_screenfd=open("/dev/fb0",O_RDWR);
    // m_basescreen = (uint32_t *)mmap(NULL,800*480*4,PROT_READ|PROT_WRITE,MAP_SHARED,m_screenfd,0);

    //打开触摸屏
    m_touchfd.store(open("/dev/input/event4",O_RDWR));
	if(m_touchfd.load() < 0)
	{
		Debug_log("open touch screen fail");
        return false;
	}
    else
    {
        Debug_log("open touch screen success: %d", m_touchfd.load());
    }
    
    m_init.store(true);
    return true;
}

bool ScreenManager::Deinit()
{
    m_init.store(false);
    if (m_touchfd.load() > 0)
    {
        if (close(m_touchfd.load()) < 0)
        {
            Debug_log("close touch screen fail111");
            return false;
        }
        else
        {
            Debug_log("close touch screen success: %d", m_touchfd.load());
        }
        
    }
    
    return true;
}

bool ScreenManager::Start()
{
    m_thread = std::thread(&ScreenManager::TouchThread,this);
    m_thread.detach();
    return true;
}

void ScreenManager::OnClick(st_Pos &pos)
{
    for (auto it : m_pageVector)
    {
        if (!it->IsOpen())
        {
            Debug_log("page not open");
            continue;
        }
        
        if (it->IsPageClick(pos))
        {
            it->OnClick(pos);
            break;
        }
    }

    if (nullptr != m_chessboardpage && m_chessboardpage->IsPageClick(pos))
    {
        m_chessboardpage->OnClick(pos);
    }
}

bool ScreenManager::OnPageOpen(std::shared_ptr<Page> page)
{
    if (nullptr == page)
    {
        Debug_log("ScreenManager::OnPageOpen page is nullptr");
        return false;
    }
    
    //todo: backup screen

    if (PageType::ChessBoardPage == page->GetPageType())
    {
        m_chessboardpage = page;
    }
    else
    {
        m_pageVector.push_back(page);
    }

    return true;
}

void ScreenManager::TouchThread()
{
    Debug_log("touch screen thread start");
    struct input_event ev;
    int raw_x = 0, raw_y = 0;
    bool has_x = false, has_y = false;

    while (true)
    {
        ssize_t n = read(m_touchfd, &ev, sizeof(ev));
        if (n != sizeof(ev)) continue;
        // Debug_log("ev.type: %d, ev.code: %d, ev.value: %d", ev.type, ev.code, ev.value);

        if (ev.type == EV_ABS) {
            if (ev.code == ABS_X) { raw_x = ev.value; has_x = true; }
            else if (ev.code == ABS_Y) { raw_y = ev.value; has_y = true; }
            // Debug_log("raw_x: %d, raw_y: %d", raw_x, raw_y);
        }
        else if (ev.type == EV_SYN && ev.code == SYN_REPORT) {
            if (has_x && has_y) {
                st_Pos position;
                // 按实际量程映射到屏幕分辨率
                position.x = raw_x * 800 / SCREEN_MAX_X;
                position.y = raw_y * 480 / SCREEN_MAX_Y;
                Debug_log("touch screen x: %lld, y: %lld", position.x, position.y);
                auto e = std::make_shared<Event>();
                e->SetEventID(EventID::E_TouchEvent);
                e->SetData(position);
                // sEventManager.PushEvent(e);

                has_x = has_y = false;
            }
        }
    }
}
