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

bool Rules::Shuai(std::shared_ptr<ChessBase> piece, st_Pos &des)
{
    return true;
}

bool Rules::Shi(std::shared_ptr<ChessBase> piece, st_Pos &des)
{
    return true;
}

bool Rules::Xiang(std::shared_ptr<ChessBase> piece, st_Pos &des)
{
    return true;
}

bool Rules::Ma(std::shared_ptr<ChessBase> piece, st_Pos &des)
{
    return true;
}

bool Rules::Ju(std::shared_ptr<ChessBase> piece, st_Pos &des)
{
    return true;
}

bool Rules::Pao(std::shared_ptr<ChessBase> piece, st_Pos &des)
{
    return true;
}

bool Rules::Bing(std::shared_ptr<ChessBase> piece, st_Pos &des)
{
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
    m_moveRules["Shuai"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Shuai(piece,des);};
    m_moveRules["Shi_r_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Shi(piece,des);};
    m_moveRules["Shi_r_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Shi(piece,des);};
    m_moveRules["Xiang_r_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Xiang(piece,des);};
    m_moveRules["Xiang_r_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Xiang(piece,des);};
    m_moveRules["Ma_r_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Ma(piece,des);};
    m_moveRules["Ma_r_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Ma(piece,des);};
    m_moveRules["Ju_r_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Ju(piece,des);};
    m_moveRules["Ju_r_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Ju(piece,des);};
    m_moveRules["Pao_r_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Pao(piece,des);};
    m_moveRules["Pao_r_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Pao(piece,des);};
    m_moveRules["Bing_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};
    m_moveRules["Bing_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};
    m_moveRules["Bing_3"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};
    m_moveRules["Bing_4"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};
    m_moveRules["Bing_5"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};

    m_moveRules["Jiang"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Shuai(piece,des);};
    m_moveRules["Shi_b_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Shi(piece,des);};
    m_moveRules["Shi_b_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Shi(piece,des);};
    m_moveRules["Xiang_b_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Xiang(piece,des);};
    m_moveRules["Xiang_b_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Xiang(piece,des);};
    m_moveRules["Ma_b_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Ma(piece,des);};
    m_moveRules["Ma_b_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Ma(piece,des);};
    m_moveRules["Ju_b_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Ju(piece,des);};
    m_moveRules["Ju_b_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Ju(piece,des);};
    m_moveRules["Pao_b_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Pao(piece,des);};
    m_moveRules["Pao_b_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Pao(piece,des);};
    m_moveRules["Zu_1"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};
    m_moveRules["Zu_2"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};
    m_moveRules["Zu_3"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};
    m_moveRules["Zu_4"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};
    m_moveRules["Zu_5"] = [this](std::shared_ptr<ChessBase> piece,st_Pos &des){return this->Bing(piece,des);};
    

    m_chessMap[std::make_shared<Piece>()] = {"shuai.png", {0,0}, EPlayer::Red, "Shuai"};
    m_chessMap[std::make_shared<Piece>()] = {"shi_r.png", {0,0}, EPlayer::Red, "Shi_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"shi_r.png", {0,0}, EPlayer::Red, "Shi_r_2"};
    m_chessMap[std::make_shared<Piece>()] = {"xiang_r.png", {0,0}, EPlayer::Red, "Xiang_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"xiang_r.png", {0,0}, EPlayer::Red, "Xiang_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ma_r.png", {0,0}, EPlayer::Red, "Ma_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ma_r.png", {0,0}, EPlayer::Red, "Ma_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ju_r.png", {0,0}, EPlayer::Red, "Ju_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ju_r.png", {0,0}, EPlayer::Red, "Ju_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"pao_r.png", {0,0}, EPlayer::Red, "Pao_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"pao_r.png", {0,0}, EPlayer::Red, "Pao_r_1"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, EPlayer::Red, "Bing_1"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, EPlayer::Red, "Bing_2"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, EPlayer::Red, "Bing_3"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, EPlayer::Red, "Bing_4"};
    m_chessMap[std::make_shared<Piece>()] = {"bing.png", {0,0}, EPlayer::Red, "Bing_5"};

    m_chessMap[std::make_shared<Piece>()] = {"jiang.png", {0,0}, EPlayer::Black, "Jiang"};
    m_chessMap[std::make_shared<Piece>()] = {"shi_b.png", {0,0}, EPlayer::Black, "Shi_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"shi_b.png", {0,0}, EPlayer::Black, "Shi_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"xiang_b.png", {0,0}, EPlayer::Black, "Xiang_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"xiang_b.png", {0,0}, EPlayer::Black, "Xiang_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"ma_b.png", {0,0}, EPlayer::Black, "Ma_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ma_b.png", {0,0}, EPlayer::Black, "Ma_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"ju_b.png", {0,0}, EPlayer::Black, "Ju_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"ju_b.png", {0,0}, EPlayer::Black, "Ju_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"pao_b.png", {0,0}, EPlayer::Black, "Pao_b_1"};
    m_chessMap[std::make_shared<Piece>()] = {"pao_b.png", {0,0}, EPlayer::Black, "Pao_b_2"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, EPlayer::Black, "Zu_1"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, EPlayer::Black, "Zu_2"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, EPlayer::Black, "Zu_3"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, EPlayer::Black, "Zu_4"};
    m_chessMap[std::make_shared<Piece>()] = {"zu.png", {0,0}, EPlayer::Black, "Zu_5"};

    m_chessboard = std::make_shared<ChessBoard>();
    
    if (nullptr != m_chessboard)
    {
        st_ChessInfo info;
        info.path = "ChessBoard.bmp";
        info.pos = {0,0};
        info.type = "ChessBoard";
        m_chessboard->Init(info);
    }

    for (auto it : m_chessMap)
    {
        if (nullptr != it.first)
        {
            if (!it.first->Init(it.second))
            {
                Debug_log("init piece failed: %s", it.second.path.c_str());
            }
        }
    }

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
        if ("ChessBoard" == info.type || info.player != m_currentPlayer) //选择棋子时点击棋盘或者点击对方棋子无效
        {
            return;
        }

        obj->Select();
        m_currentStep = StepDefine::Step_MovePiece;
        m_currentSelectPiece = obj;
    }
    else if (StepDefine::Step_MovePiece == m_currentStep) //这一步是要移动棋子
    {
        if ("ChessBoard" == info.type) //点击棋盘：走子
        {
            if (MovePiece(m_currentSelectPiece,pos)) //判断是否能走子
            {
                m_currentSelectPiece->Move(pos); //将棋子移动到点击位置
                m_currentSelectPiece = nullptr;
                m_currentStep = StepDefine::Step_SelectPiece;
                ChangePlayer();
            }
        }
        else if (info.player != m_currentPlayer) //点击对方棋子：吃子
        {
            if (MovePiece(m_currentSelectPiece,pos)) //判断是否能走子
            {
                if (nullptr != m_currentSelectPiece) 
                {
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

bool Rules::MovePiece(std::shared_ptr<ChessBase> obj, st_Pos &pos)
{
    return false;
}
