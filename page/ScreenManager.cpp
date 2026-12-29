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
    m_touchfd.store(open("/dev/input/event0",O_RDWR));
	if(m_touchfd.load() < 0)
	{
		Debug_log("open touch screen fail");
        return false;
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
            Debug_log("close touch screen fail");
            return false;
        }
        else
        {
            Debug_log("close touch screen success");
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
    struct input_event xy;
    Event e;
    
    while (true)
    {
        st_Pos position;
        //防抖
        usleep(80000);
        //读取触摸屏数据
        read(m_touchfd,&xy,sizeof(xy));
        if(xy.type == EV_ABS)  //如果事件类型为触摸屏
        {   
            if (xy.code == ABS_X )//获取x轴坐标
            {
                position.x = xy.value;
            }
        }

        read(m_touchfd,&xy,sizeof(xy));
        if(xy.type == EV_ABS)  //如果事件类型为触摸屏
        {   
            if (xy.code == ABS_Y )//获取x轴坐标
            {
                position.y = xy.value;
            }
        }

        Debug_log("touch x: %d, y: %d", position.x, position.y);
        e.SetEventID(EventID::E_TouchEvent);
        e.SetData(position);
        sEventManager.PushEvent(std::shared_ptr<Event>(&e));

        //sleep(2);
    }
}
