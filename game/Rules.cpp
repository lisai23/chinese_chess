#include "Rules.h"
#include "Piece.h"
#include "ChessBoard.h"

Rules::Rules(/* args */)
{
}

void Rules::ChangePlayer()
{
    if (EPlayer::Red == m_currentPlayer)
    {
        m_currentPlayer = EPlayer::Black;
    }
    else
    {
        m_currentPlayer = EPlayer::Red;
    }
    
}

bool Rules::Rule1(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    st_Pos cur_pos = piece->getInfo().pos;
    if (pos.x != cur_pos.x && pos.y != cur_pos.y)
    {
        return false;//不能斜着走
    }

    return true;
}

bool Rules::Rule2(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    st_Pos cur_pos = piece->getInfo().pos;
    if ((pos.x - cur_pos.x > 1 || pos.x - cur_pos.x < -1) || (pos.y - cur_pos.y > 1 || pos.y - cur_pos.y < -1))
    {
        return false;//不能走多步
    }
    return true;
}

bool Rules::Rule3(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    EPlayer player = piece->getInfo().player;
    st_Pos cur_pos = piece->getInfo().pos;
    if (EPlayer::Red == player)
    {
        if (pos.x < 4 || pos.x > 6 || pos.y > 3) //此处y不会小于1，否则前面pos会转换失败
        {
            return false;//帅不能走出九宫格
        }
    }
    else
    {
        if (pos.x < 4 || pos.x > 6 || pos.y < 8) //此处y不会大于10，否则前面pos会转换失败
        {
            return false;//将不能走出九宫格
        }
    }

    return true;
}

bool Rules::Rule4(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    st_Pos cur_pos = piece->getInfo().pos;
    if (pos.x == cur_pos.x && pos.y == cur_pos.y)
    {
        return false;//士只能斜着走
    }
    return true;
}

bool Rules::Rule5(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    st_Pos cur_pos = piece->getInfo().pos;
    if ((pos.x - cur_pos.x != 2 && pos.x - cur_pos.x != -2) || (pos.y - cur_pos.y != 2 && pos.y - cur_pos.y != -2))
    {
        return false;//象只能走田
    }
    return true;
}

bool Rules::Rule6(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    st_Pos cur_pos = piece->getInfo().pos;

    st_Pos eye_pos;//象眼
    if (pos.x > cur_pos.x)
        eye_pos.x = cur_pos.x + 1;
    else
        eye_pos.x = cur_pos.x - 1;
    
    if (pos.y > cur_pos.y)
        eye_pos.y = cur_pos.y + 1;
    else
        eye_pos.y = cur_pos.y - 1;
    
    if (nullptr != m_chessboard->GetChessByPoint(eye_pos))
    {
        return false;//被塞象眼
    }
    return true;
}

bool Rules::Rule7(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    EPlayer player = piece->getInfo().player;
    if (EPlayer::Red == player)
    {
        if (pos.y > 5)
        {
            return false;//象不能过河
        }
    }
    else
    {
        if (pos.y < 6)
        {
            return false;//象不能过河
        }
    }
    return false;
}

bool Rules::Rule8(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    st_Pos cur_pos = piece->getInfo().pos;
    //马走日
    bool move = false;
    if ((pos.x - cur_pos.x == 2 || pos.x - cur_pos.x == -2) && (pos.y - cur_pos.y == 1 || pos.y - cur_pos.y == -1))
    {
        move = true;
    }
    if ((pos.y - cur_pos.y == 2 || pos.y - cur_pos.y == -2) && (pos.x - cur_pos.x == 1 || pos.x - cur_pos.x == -1))
    {
        move = true;
    }
    
    if (!move)
    {
        return false;
    }
    return true;
}

bool Rules::Rule9(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    st_Pos cur_pos = piece->getInfo().pos;
    st_Pos leg_pos;//马腿
    if (pos.x - cur_pos.x == 2)
        leg_pos.x = cur_pos.x + 1;
        leg_pos.y = cur_pos.y;
    
    if (pos.x - cur_pos.x == -2)
        leg_pos.x = cur_pos.x - 1;
        leg_pos.y = cur_pos.y;

    if (pos.y - cur_pos.y == 2)
        leg_pos.y = cur_pos.y + 1;
        leg_pos.x = cur_pos.x;
    
    if (pos.y - cur_pos.y == -2)
        leg_pos.y = cur_pos.y - 1;
        leg_pos.x = cur_pos.x;
    
    if (nullptr != m_chessboard->GetChessByPoint(leg_pos))
    {
        return false;//被蹩马腿
    }
    return true;
}

bool Rules::Rule10(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    st_Pos cur_pos = piece->getInfo().pos;
    st_Pos tmp_pos;
    if (pos.x == cur_pos.x)
    {
        tmp_pos.x = pos.x;
        int64_t begin_y = cur_pos.y;
        int64_t end_y = cur_pos.y;
        if (pos.y > cur_pos.y)
        {
            begin_y = cur_pos.y+1;
            end_y = pos.y;
        }
        else
        {
            begin_y = pos.y+1;
            end_y = cur_pos.y;
        }

        for (auto i = begin_y; i < end_y; i++)
        {
            tmp_pos.y = i;
            if (nullptr != m_chessboard->GetChessByPoint(tmp_pos))
            {
                return false;
            }
        }
    }

    if (pos.y == cur_pos.y)
    {
        tmp_pos.y = pos.y;
        int64_t begin_x = cur_pos.x;
        int64_t end_x = cur_pos.x;
        if (pos.x > cur_pos.x)
        {
            begin_x = cur_pos.x+1;
            end_x = pos.x;
        }
        else
        {
            begin_x = pos.x+1;
            end_x = cur_pos.x;
        }

        for (auto i = begin_x; i < end_x; i++)
        {
            tmp_pos.x = i;
            if (nullptr != m_chessboard->GetChessByPoint(tmp_pos))
            {
                return false;
            }
        }
    }
    return true;
}

bool Rules::Rule11(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    st_Pos cur_pos = piece->getInfo().pos;
    st_Pos tmp_pos;
    if (pos.x == cur_pos.x)
    {
        tmp_pos.x = pos.x;
        int64_t begin_y = cur_pos.y;
        int64_t end_y = cur_pos.y;
        if (pos.y > cur_pos.y)
        {
            begin_y = cur_pos.y+1;
            end_y = pos.y;
        }
        else
        {
            begin_y = pos.y+1;
            end_y = cur_pos.y;
        }

        int32_t count = 0;
        for (auto i = begin_y; i < end_y; i++)
        {
            tmp_pos.y = i;
            if (nullptr != m_chessboard->GetChessByPoint(tmp_pos))
            {
                count++;
            }
        }
        if (count > 1 || (1 == count && nullptr == m_chessboard->GetChessByPoint(tmp_pos)))
        {
            return false;
        }
        
    }

    if (pos.y == cur_pos.y)
    {
        tmp_pos.y = pos.y;
        int64_t begin_x = cur_pos.x;
        int64_t end_x = cur_pos.x;
        if (pos.x > cur_pos.x)
        {
            begin_x = cur_pos.x+1;
            end_x = pos.x;
        }
        else
        {
            begin_x = pos.x+1;
            end_x = cur_pos.x;
        }

        int32_t count = 0;
        for (auto i = begin_x; i < end_x; i++)
        {
            tmp_pos.x = i;
            if (nullptr != m_chessboard->GetChessByPoint(tmp_pos))
            {
                count++;
            }
        }
        if (count > 1 || (1 == count && nullptr == m_chessboard->GetChessByPoint(tmp_pos)))
        {
            return false;
        }
    }
    return true;
}

bool Rules::Rule12(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    EPlayer player = piece->getInfo().player;
    st_Pos cur_pos = piece->getInfo().pos;
    if (EPlayer::Red == player)
    {
        if (pos.y < cur_pos.y)
        {
            return false; //兵不能后退
        }
    }
    else if (EPlayer::Black == player)
    {
        if (pos.y > cur_pos.y)
        {
            return false; //兵不能后退
        }
    }
    return true;
}

bool Rules::Rule13(std::shared_ptr<ChessBase> piece, st_Pos &pos)
{
    EPlayer player = piece->getInfo().player;
    st_Pos cur_pos = piece->getInfo().pos;
    if (EPlayer::Red == player)
    {
        if (cur_pos.y < 6 && pos.x != cur_pos.x) 
        {
            return false;//未过河不能横着走
        }
    }
    else
    {
        if (cur_pos.y > 5 && pos.x != cur_pos.x) 
        {
            return false;//未过河不能横着走
        }
    }
    return true;
}

Rules::~Rules()
{
    if (m_init.load())
    {
        if (!Deinit())
        {
            Debug_log("Rules Deinit failed");
            return;
        }
    }
    Debug_log("Rules destructure success");
}

Rules &Rules::Instance()
{
    static Rules instance;
    return instance;
}

bool Rules::Init()
{
    m_moveRules[RuleID::RuleID_1] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule1(piece,des);};
    m_moveRules[RuleID::RuleID_2] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule2(piece,des);};
    m_moveRules[RuleID::RuleID_3] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule3(piece,des);};
    m_moveRules[RuleID::RuleID_4] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule4(piece,des);};
    m_moveRules[RuleID::RuleID_5] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule5(piece,des);};
    m_moveRules[RuleID::RuleID_6] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule6(piece,des);};
    m_moveRules[RuleID::RuleID_7] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule7(piece,des);};
    m_moveRules[RuleID::RuleID_8] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule8(piece,des);};
    m_moveRules[RuleID::RuleID_9] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule9(piece,des);};
    m_moveRules[RuleID::RuleID_10] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule10(piece,des);};
    m_moveRules[RuleID::RuleID_11] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule11(piece,des);};
    m_moveRules[RuleID::RuleID_12] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule12(piece,des);};
    m_moveRules[RuleID::RuleID_13] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Rule13(piece,des);};
    

    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Shuai,"shuai.png", {5,1}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_3}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Shi,"shi_r.png", {4,0}, EPlayer::Red, {RuleID::RuleID_2,RuleID::RuleID_3,RuleID::RuleID_4}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Shi,"shi_r.png", {6,1}, EPlayer::Red, {RuleID::RuleID_2,RuleID::RuleID_3,RuleID::RuleID_4}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Xiang,"xiang_r.png", {3,1}, EPlayer::Red, {RuleID::RuleID_5,RuleID::RuleID_6,RuleID::RuleID_7}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Xiang,"xiang_r.png", {7,1}, EPlayer::Red, {RuleID::RuleID_5,RuleID::RuleID_6,RuleID::RuleID_7}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Ma,"ma_r.png", {2,1}, EPlayer::Red, {RuleID::RuleID_8,RuleID::RuleID_9}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Ma,"ma_r.png", {8,1}, EPlayer::Red, {RuleID::RuleID_8,RuleID::RuleID_9}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Ju,"ju_r.png", {1,1}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_10}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Ju,"ju_r.png", {9,1}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_10}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Pao,"pao_r.png", {2,3}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_11}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Pao,"pao_r.png", {8,3}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_11}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Bing,"bing.png", {1,4}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Bing,"bing.png", {3,4}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Bing,"bing.png", {5,4}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Bing,"bing.png", {7,4}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Bing,"bing.png", {9,4}, EPlayer::Red, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};

    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Jiang,"jiang.png", {5,10}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_3}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Shi,"shi_b.png", {4,10}, EPlayer::Black, {RuleID::RuleID_2,RuleID::RuleID_3,RuleID::RuleID_4}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Shi,"shi_b.png", {6,10}, EPlayer::Black, {RuleID::RuleID_2,RuleID::RuleID_3,RuleID::RuleID_4}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Xiang,"xiang_b.png", {3,10}, EPlayer::Black, {RuleID::RuleID_5,RuleID::RuleID_6,RuleID::RuleID_7}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Xiang,"xiang_b.png", {7,10}, EPlayer::Black, {RuleID::RuleID_5,RuleID::RuleID_6,RuleID::RuleID_7}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Ma,"ma_b.png", {2,10}, EPlayer::Black, {RuleID::RuleID_8,RuleID::RuleID_9}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Ma,"ma_b.png", {8,10}, EPlayer::Black, {RuleID::RuleID_8,RuleID::RuleID_9}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Ju,"ju_b.png", {1,10}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_10}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Ju,"ju_b.png", {9,10}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_10}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Pao,"pao_b.png", {2,8}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_11}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Pao,"pao_b.png", {8,8}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_11}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Zu,"zu.png", {1,7}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Zu,"zu.png", {3,7}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Zu,"zu.png", {5,7}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Zu,"zu.png", {7,7}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};
    m_chessMap[std::make_shared<Piece>()] = {ChessID::ChessID_Zu,"zu.png", {9,7}, EPlayer::Black, {RuleID::RuleID_1,RuleID::RuleID_2,RuleID::RuleID_12,RuleID::RuleID_13}};

    m_chessboard = std::make_shared<ChessBoard>();
    
    if (nullptr != m_chessboard)
    {
        st_ChessInfo info;
        info.id = ChessID::ChessID_ChessBoard;
        info.path = "ChessBoard.bmp";
        info.pos = {0,0};
        m_chessboard->Init(info);
    }

    Debug_log("before chess init");
    for (auto it : m_chessMap)
    {
        if (nullptr != it.first)
        {
            if (!it.first->Init(it.second))
            {
                Debug_log("init piece failed: %s", it.second.path.c_str());
            }
            m_chessboard->PutChess(it.first,it.second.pos);
        }
    }
    Debug_log("after chess init");

    m_init.store(true);
    return true;
}

bool Rules::Deinit()
{
    m_init.store(false);
    return true;
}

bool Rules::Start()
{
    st_Pos pos = {0,0};
    m_chessboard->Display(pos);
    for (auto it : m_chessMap)
    {
        if (nullptr != it.first)
        {
            it.first->Clear();
            it.first->Display(it.second.pos);
        }
    }

    m_currentPlayer = EPlayer::Red; //红方先行
    m_currentStep = StepDefine::Step_SelectPiece; //第一步：选择要走的棋子
    m_currentSelectPiece = nullptr;

    return true;
}

void Rules::Step(std::shared_ptr<ChessBase> obj, st_Pos &pos)
{
    if (nullptr == obj)
    {
        Debug_log("obj is nullptr");
        return;
    }
    
    st_ChessInfo info = obj->getInfo();
    if (StepDefine::Step_SelectPiece == m_currentStep) //这一步是要选择棋子
    {
        if (ChessID::ChessID_ChessBoard == info.id || info.player != m_currentPlayer) //选择棋子时点击棋盘或者点击对方棋子无效
        {
            return;
        }

        obj->Select();
        m_currentStep = StepDefine::Step_MovePiece;
        m_currentSelectPiece = obj;
    }
    else if (StepDefine::Step_MovePiece == m_currentStep) //这一步是要移动棋子
    {
        if (ChessID::ChessID_ChessBoard == info.id) //点击棋盘：走子
        {
            if (MoveRules(m_currentSelectPiece,pos)) //判断是否能走子
            {
                m_chessboard->PutChess(m_currentSelectPiece, pos);
                m_currentSelectPiece->Move(pos); //将棋子移动到点击位置
                m_currentSelectPiece = nullptr;
                m_currentStep = StepDefine::Step_SelectPiece;
                ChangePlayer();
            }
        }
        else if (info.player != m_currentPlayer) //点击对方棋子：吃子
        {
            if (MoveRules(m_currentSelectPiece,pos)) //判断是否能走子
            {
                if (nullptr != m_currentSelectPiece) 
                {
                    m_chessboard->PutChess(m_currentSelectPiece, pos);
                    m_currentSelectPiece->Eat(obj); //吃子
                    m_currentSelectPiece = nullptr;
                    m_currentStep = StepDefine::Step_SelectPiece;
                    ChangePlayer();
                }
            }
        }
        else if (info.player == m_currentPlayer) //如果点击的是自己的棋子
        {
            if (m_currentSelectPiece == obj)//如果点击的是当前选择的棋子
            {
                m_currentSelectPiece->Unselect();//取消选择
                m_currentSelectPiece = nullptr;
            }
            else //如果选择的是自己的其他棋子，切换选择的棋子
            {
                m_currentSelectPiece->Unselect();
                m_currentSelectPiece = obj;
                m_currentSelectPiece->Select();
            }
        }
        else
        {
            /* do nothing */
        }
        
    }
    else
    {
        /* do nothing */
    }
}

bool Rules::MoveRules(std::shared_ptr<ChessBase> obj, st_Pos &pos)
{
    if (nullptr == obj)
    {
        Debug_log("obj is nullptr");
        return false;
    }
    
    std::vector<RuleID> &rules = obj->getInfo().ruls;

    for (auto it: m_moveRules)
    {
        if (m_moveRules.count(it.first) > 0)
        {
            if (!it.second(obj,pos))
            {
                return false;
            }
        }
    }
    
    return true;
}
