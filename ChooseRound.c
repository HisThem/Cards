#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>

enum elements {//元素
    water,
    fire,
    rock,
    thunder,
};

enum chara {//角色名
    NingGuang,//凝光
    ShanHuGongxinhai,//珊瑚宫心海
    FeiXieer,//菲谢尔
    BanNite,//班尼特
};

struct Character {//角色
    enum chara name;
    int health;
    enum elements property;
    char *txtfunction;
    int FightFor;//0 for None, 1 for me, -1 for the opposite
} character[4] = {

    {//0:凝光
        .name = NingGuang,
        .health = 10,
        .property = rock,
    },
    {//1:珊瑚宫心海
        .name = ShanHuGongxinhai,
        .health = 10,
        .property = water
    },
    {//2:菲谢尔
        .name = FeiXieer,
        .health = 10,
        .property = thunder
    },
    {//3:班尼特
        .name = BanNite,
        .health = 10,
        .property = fire
    }

};

//快捷函数：显示白色文字，字体默认为原神内置字体，颜色为白色
SDL_Texture* TextureToDisplayText(const char *readytext, int fontsize, SDL_Renderer *txtrenderer){
    TTF_Font *font_GameStart = TTF_OpenFont("./res/zh-cn.ttf", fontsize);//字号150
    SDL_Color color_txtGamestart = {0xff, 0xff, 0xff, 0xff};//白色字体
    SDL_Surface *surface_txtGameStart = TTF_RenderUTF8_Blended(font_GameStart, readytext, color_txtGamestart);    
    return SDL_CreateTextureFromSurface(txtrenderer, surface_txtGameStart);
}
//快捷函数：判断鼠标点到框上
int RectIsClicked(SDL_Rect *RectClicked, SDL_Event *EventClicked){
    return EventClicked->motion.x >= RectClicked->x && EventClicked->motion.x < RectClicked->x + RectClicked->w &&
            EventClicked->motion.y >= RectClicked->y && EventClicked->motion.y < RectClicked->y + RectClicked->h;
}


int SDL_main(int argc, char *argv[]){
//**准备工作
    //初始化
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG);
    TTF_Init();
    
    //创建窗口
    SDL_Window* window = SDL_CreateWindow("七圣召唤", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 800, SDL_WINDOW_SHOWN);
    if(window == NULL){
        printf("Error: Failed to create a window");
        return 1;
    }
    //取得窗口大小
    int windowWidth, windowHeight;
    SDL_GetWindowSize(window, &windowWidth, &windowHeight);

    //创建渲染器
    SDL_Renderer * renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if(renderer == NULL){
        printf("Error: Failed to create a renderer");
        return 1;
    }

//**角色：
    //加载角色卡片，卡片介绍
        SDL_Texture *texture_Character[4];
        SDL_Texture *texture_ChaExp[4];
        //  凝光
        SDL_Surface *surface_NingGuang = IMG_Load("./res/NingGuang.png");//卡牌
        texture_Character[0] = SDL_CreateTextureFromSurface(renderer, surface_NingGuang);
        SDL_FreeSurface(surface_NingGuang);
        SDL_Surface *surface_NingGuangExp = IMG_Load("./res/NingGuangExp.png");//介绍
        texture_ChaExp[0] = SDL_CreateTextureFromSurface(renderer, surface_NingGuangExp);
        SDL_FreeSurface(surface_NingGuangExp);

        //  珊瑚宫心海
        SDL_Surface *surface_ShanHuGongxinhai = IMG_Load("./res/ShanHuGongxinhai.png");
        texture_Character[1] = SDL_CreateTextureFromSurface(renderer, surface_ShanHuGongxinhai);
        SDL_FreeSurface(surface_ShanHuGongxinhai);
        SDL_Surface *surface_ShanHuGongxinhaiExp = IMG_Load("./res/ShanHuGongxinhaiExp.png");
        texture_ChaExp[1] = SDL_CreateTextureFromSurface(renderer, surface_ShanHuGongxinhaiExp);
        SDL_FreeSurface(surface_ShanHuGongxinhaiExp);

        //  菲谢尔
        SDL_Surface *surface_FeiXieer = IMG_Load("./res/FeiXieer.png");
        texture_Character[2] = SDL_CreateTextureFromSurface(renderer, surface_FeiXieer);
        SDL_FreeSurface(surface_FeiXieer);
        SDL_Surface *surface_FeiXieerExp = IMG_Load("./res/FeiXieerExp.png");
        texture_ChaExp[2] = SDL_CreateTextureFromSurface(renderer, surface_FeiXieerExp);
        SDL_FreeSurface(surface_FeiXieerExp);

        //  班尼特
        SDL_Surface *surface_BanNite = IMG_Load("./res/BanNite.png");
        texture_Character[3] = SDL_CreateTextureFromSurface(renderer, surface_BanNite);
        SDL_FreeSurface(surface_BanNite);
        SDL_Surface *surface_BanNiteExp = IMG_Load("./res/BanNiteExp.png");
        texture_ChaExp[3] = SDL_CreateTextureFromSurface(renderer, surface_BanNiteExp);
        SDL_FreeSurface(surface_BanNiteExp);
    //加载选定图案
        SDL_Surface *surface_chosen = IMG_Load("./res/chosen.png");
        SDL_Texture *textrue_chosen = SDL_CreateTextureFromSurface(renderer, surface_chosen);
        SDL_FreeSurface(surface_chosen);


//**选牌界面
        //加载：背景
        SDL_Surface *surface_ChooseBackground = IMG_Load("./res/ChooseBackground.png");
        SDL_Texture *texture_ChooseBackground = SDL_CreateTextureFromSurface(renderer, surface_ChooseBackground);
        SDL_FreeSurface(surface_ChooseBackground);

        //加载：“请选择出战卡牌”
        SDL_Texture *texture_txtChooseCard = TextureToDisplayText("请选择出战角色", 50, renderer);
        SDL_Rect rect_txtChooseCard;
        SDL_QueryTexture(texture_txtChooseCard, NULL, NULL, &rect_txtChooseCard.w, &rect_txtChooseCard.h);
        rect_txtChooseCard.x = (windowWidth - rect_txtChooseCard.w) / 2;
        rect_txtChooseCard.y = (windowWidth - rect_txtChooseCard.h) / 8 - 100;

        //加载：规则
        SDL_Texture *texture_txtChooseCard2 = TextureToDisplayText("至多可选三个角色。点击角色卡牌以选择，再次点击以取消选择", 20, renderer);
        SDL_Rect rect_txtChooseCard2;
        SDL_QueryTexture(texture_txtChooseCard2, NULL, NULL, &rect_txtChooseCard2.w, &rect_txtChooseCard2.h);
        rect_txtChooseCard2.x = (windowWidth - rect_txtChooseCard2.w) / 2;
        rect_txtChooseCard2.y = (windowWidth - rect_txtChooseCard2.h) / 4 + 400;
        
        //加载：“错误提示：请选择一至三个角色”（若选人不合法，则显示）
        SDL_Surface *surface_ChooseWarning = IMG_Load("./res/Warning.png");
        SDL_Texture *texture_ChooseWarning = SDL_CreateTextureFromSurface(renderer, surface_ChooseWarning);
        SDL_FreeSurface(surface_ChooseWarning);

        //加载：卡牌四张
        SDL_Rect rect[4];
        rect[0].x = (windowWidth - 140) / 2 - 300;
        rect[1].x = (windowWidth - 140) / 2 - 100;
        rect[2].x = (windowWidth - 140) / 2 + 100;
        rect[3].x = (windowWidth - 140) / 2 + 300;
        rect[0].y = (windowHeight - 240) / 2 - 50;
        rect[1].y = (windowHeight - 240) / 2 - 50;
        rect[2].y = (windowHeight - 240) / 2 - 50;
        rect[3].y = (windowHeight - 240) / 2 - 50;
        rect[0].w = 140;
        rect[1].w = 140;
        rect[2].w = 140;
        rect[3].w = 140;
        rect[0].h = 240;
        rect[1].h = 240;
        rect[2].h = 240;
        rect[3].h = 240;

        //加载：卡片介绍
        SDL_Rect rect_cardExp = {
            .x = 10,
            .y = 10,
            .w = 621,
            .h = 490
        };

        //加载：前往挑战
        SDL_Surface *surface_StartChallenge = IMG_Load("./res/StartChallenge.png");
        SDL_Texture *texture_StartChallenge = SDL_CreateTextureFromSurface(renderer, surface_StartChallenge);
        SDL_Rect rect_StartChallenge = {
            .x = (windowWidth - 250) / 2,
            .y = (windowHeight - 60) / 2 + 200,
            .w = 250,
            .h = 60
        };

    //声明判定条件
    SDL_Event event_ChooseCard;
    SDL_Event event_ChooseWarning;
    int running = 1;
    int warunning = 1;
    int flag[4] = {0};
    int fflag = -1;
    int count = 0;
    //显示界面与运行

        //循环显示
    while(running){
            //显示：选泽卡片界面
        SDL_RenderClear(renderer);

        SDL_RenderCopy(renderer, texture_ChooseBackground, NULL, NULL);//背景
        SDL_RenderCopy(renderer, texture_txtChooseCard, NULL, &rect_txtChooseCard);//请选择卡牌
        SDL_RenderCopy(renderer, texture_txtChooseCard2, NULL, &rect_txtChooseCard2);//规则
        SDL_RenderCopy(renderer, texture_Character[0], NULL, &rect[0]);//卡牌
        SDL_RenderCopy(renderer, texture_Character[1], NULL, &rect[1]);//卡牌
        SDL_RenderCopy(renderer, texture_Character[2], NULL, &rect[2]);//卡牌
        SDL_RenderCopy(renderer, texture_Character[3], NULL, &rect[3]);//卡牌
        SDL_RenderCopy(renderer, texture_StartChallenge, NULL, &rect_StartChallenge);//“前往挑战”按

            //显示：已选择卡牌
        for(int i = 0; i < 4; i++){
            if(flag[i] == 1){
                SDL_RenderCopy(renderer, textrue_chosen, NULL, &rect[i]);
            }
        }
            //显示角色介绍
        if(fflag != -1){
            SDL_RenderCopy(renderer, texture_ChaExp[fflag], NULL, &rect_cardExp);    
        }
        
        SDL_RenderPresent(renderer);

        warunning = 1;
        while(warunning){

            SDL_WaitEvent(&event_ChooseCard);
            switch(event_ChooseCard.type){
                case SDL_QUIT://退出
                    return 0;
                    break;
                case SDL_MOUSEBUTTONUP:
                    warunning = 0;
                    if(event_ChooseCard.button.button == SDL_BUTTON_LEFT){//左键
                        fflag = -1;//左键任意处即可关闭解释界面
                        if (RectIsClicked(&rect_StartChallenge, &event_ChooseCard)){//如果按下”前往挑战“按钮
                            if(count >= 1 && count <= 3){//选1~3个人可以
                                running = 0;
                            }else if(count == 0 || count == 4){//选0/4个人报错
                                printf("Error: count now is %d\n", count);
                                SDL_RenderCopy(renderer, texture_ChooseWarning, NULL, NULL);//警告                                    
                                SDL_RenderPresent(renderer);

                                while(1){
                                    SDL_WaitEvent(&event_ChooseWarning);
                                    if(event_ChooseWarning.type == SDL_MOUSEBUTTONUP || event_ChooseWarning.type == SDL_KEYUP){
                                        SDL_RenderClear(renderer);
                                        break;

                                    }else if(event_ChooseWarning.type == SDL_QUIT){
                                        return 0;
                                    }
                                }
                            }
                        }else {
                            for(int i = 0; i < 4; i++) {//鼠标左键：选定
                                if (RectIsClicked(&rect[i], &event_ChooseCard)){
                                    if(flag[i] == 0){//若未选定
                                        flag[i] = 1;
                                        count++;

                                    }else{//若已选定，则不渲染
                                        flag[i] = 0;
                                        count--; 
                                    }
                                } 
                            }

                        }
                    }if(event_ChooseCard.button.button == SDL_BUTTON_RIGHT){//右键
                        for(int i = 0; i < 4; i++) {//判断鼠标右键点到哪个
                            if (RectIsClicked(&rect[i], &event_ChooseCard)){
                                fflag = i;
                            }
                        }
                    }
                    break;
                default:
                    break;

            }

        }
        SDL_Delay(5);
    }


    SDL_RenderClear(renderer);

//**选关界面
    //关卡数
    int round = 0;//关卡从1开始

    //加载选关背景
        //此处省事先用选角色的背景
    
    //加载牌桌背景（为了没用的淡出效果）
    SDL_Surface *surface_background = IMG_Load("./res/Table_Background.png");
    SDL_Texture *texture_background = SDL_CreateTextureFromSurface(renderer, surface_background);
    SDL_FreeSurface(surface_background);

    //加载选关文字
    SDL_Texture *texture_txtchooseround = TextureToDisplayText("选择关卡", 50, renderer);   
    SDL_Rect rect_txtChooseround;
    SDL_QueryTexture(texture_txtchooseround, NULL, NULL, &rect_txtChooseround.w, &rect_txtChooseround.h);
    rect_txtChooseround.x = (windowWidth - rect_txtChooseround.w) / 2;
    rect_txtChooseround.y = (windowHeight - rect_txtChooseround.h) / 4;

    //加载关卡按钮（现在只有关卡一）
    SDL_Surface *surface_round1 = IMG_Load("./res/Round1.png");
    SDL_Texture *texture_round1 = SDL_CreateTextureFromSurface(renderer, surface_round1);
    SDL_FreeSurface(surface_round1);
    SDL_Rect rect_round[4] = {
        {
            //空着别填
        },
        {//关卡一
        .x = (windowWidth - 440) / 2,
        .y = (windowHeight - 100) / 2,
        .w = 440,
        .h = 100,
        }   
        //可在此添加关卡
    };
    //显示：“选择关卡”、按钮“关卡一”、背景
    SDL_RenderCopy(renderer, texture_ChooseBackground, NULL, NULL);
    SDL_RenderCopy(renderer, texture_txtchooseround, NULL, &rect_txtChooseround);
    SDL_RenderCopy(renderer, texture_round1, NULL, &rect_round[1]);

    SDL_RenderPresent(renderer);
    //判断是否点击关卡按钮
    SDL_Event event_ChooseRound;
    running = 1;
    while(running){
        SDL_WaitEvent(&event_ChooseRound);
        switch(event_ChooseRound.type){
            case SDL_QUIT:
                return 0;
                break;
            case SDL_MOUSEBUTTONUP:
                if(RectIsClicked(&rect_round[1], &event_ChooseRound)){
                    running = 0;
                    round = 1;
                }
        }
    }
    SDL_Delay(100);
    for(int alpha = 255; alpha > 0; alpha -= 25){
        SDL_RenderClear(renderer);

        SDL_SetTextureAlphaMod(texture_ChooseBackground, alpha);
        SDL_SetTextureAlphaMod(texture_txtchooseround, alpha);
        SDL_SetTextureAlphaMod(texture_round1, alpha);

        // SDL_RenderCopy(renderer, texture_background, NULL, NULL);
        SDL_RenderCopy(renderer, texture_ChooseBackground, NULL, NULL);
        SDL_RenderCopy(renderer, texture_txtchooseround, NULL, &rect_txtChooseround);
        SDL_RenderCopy(renderer, texture_round1, NULL, &rect_round[1]);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
        
    }
    //等会
    SDL_Delay(500);

//**开始动画
    //加载牌桌
        //选关卡的时候加载过了

    //显示一个Start表示开始游戏
    TTF_Font *font_GameStart = TTF_OpenFont("./res/zh-cn.ttf", 150);//字号150
    SDL_Color color_txtGamestart = {0xff, 0xff, 0xff, 0xff};//白色字体
    SDL_Surface *surface_txtGameStart = TTF_RenderUTF8_Blended(font_GameStart, "Start", color_txtGamestart);    
    SDL_Texture *texture_txtGameStart = SDL_CreateTextureFromSurface(renderer, surface_txtGameStart);
    SDL_Rect rect_txtGameStart = {
        .x = (windowWidth - surface_txtGameStart->w) / 2,//保持其在屏幕正中间（横向）
        .y = (windowHeight - surface_txtGameStart->h) / 2, //纵向
        };
    SDL_QueryTexture(texture_txtGameStart, NULL, NULL, &rect_txtGameStart.w, &rect_txtGameStart.h);
    SDL_RenderCopy(renderer, texture_txtGameStart, NULL, &rect_txtGameStart); 
    SDL_RenderPresent(renderer);
    SDL_Delay(800);

    //淡入牌桌
    for(int alpha = 0; alpha <= 255; alpha+= 10){
        SDL_RenderClear(renderer);

        SDL_SetTextureAlphaMod(texture_background, alpha);
        SDL_RenderCopy(renderer, texture_background, NULL, NULL);
        SDL_RenderCopy(renderer, texture_txtGameStart, NULL, &rect_txtGameStart);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    //文字淡出
    for (int alpha = 255; alpha > 0; alpha -= 25) {
        SDL_SetTextureAlphaMod(texture_txtGameStart, alpha);//设置文字纹理透明度
        SDL_RenderCopy(renderer, texture_background, NULL, NULL);//渲染背景
        SDL_RenderCopy(renderer, texture_txtGameStart, NULL, &rect_txtGameStart);//渲染文字
        SDL_RenderPresent(renderer);//刷新渲染器
        SDL_RenderClear(renderer);
        SDL_Delay(16);//等待一帧
    };
    SDL_FreeSurface(surface_txtGameStart);
    SDL_Delay(1000);

    SDL_RenderClear(renderer);

//**正式打牌
   
    //加载角色
        //已在开头加载
    
    //摆牌
    SDL_Rect rect_1Cha = {//选择一个
        .x = (windowWidth - 120) / 2,
        .y = (windowHeight - 206) / 2,
        .w = 120,
        .h = 206
    };
    SDL_Rect rect_2Cha[2] = {
        {
        .x = (windowWidth - 120) / 2 - 90,
        .y = 480,
        .w = 120,
        .h = 206
        },
        {
        .x = (windowWidth - 120) / 2 + 90,
        .y = 480,
        .w = 120,
        .h = 206
        }
    };
    SDL_Rect rect_3Cha[3] = {
        {
        .x = (windowWidth - 120) / 2 - 180,
        .y = 480,
        .w = 120,
        .h = 206
        },
        {
        .x = (windowWidth - 120) / 2,
        .y = 480,
        .w = 120,
        .h = 206 
        },
        {
        .x = (windowWidth - 120) / 2 + 180,
        .y = 480,
        .w = 120,
        .h = 206
        }
    };

    //对手牌
    SDL_Rect rect_oppositeCha = {
        .x = (windowWidth - 120) / 2,
        .y = 480,
        .w = 120,
        .h = 206
    };  
    
    //璇玑屏
    SDL_Surface *surface_XuanJiPing = IMG_Load("./res/XuanJiPing.png");
    SDL_Texture *texture_XuanJiPing = SDL_CreateTextureFromSurface(renderer, surface_XuanJiPing);
    SDL_FreeSurface(surface_XuanJiPing);
    SDL_Rect rect_XuanJiPing = {
        .w = 136,
        .h = 206
    };
    




    SDL_RenderCopy(renderer, texture_background, NULL, NULL);
    // SDL_RenderCopy(renderer, texture_NingGuang, NULL, &rect_3Cha[0]);
    // SDL_RenderCopy(renderer, texture_BanNite, NULL, &rect_3Cha[1]);
    // SDL_RenderCopy(renderer, texture_FeiXieer, NULL, &rect_3Cha[2]);

    SDL_RenderPresent(renderer);
    SDL_RenderClear(renderer);


    SDL_Delay(1500);    

//Destroy Textures
    SDL_DestroyTexture(texture_background);
    SDL_DestroyTexture(texture_txtGameStart);
    SDL_DestroyTexture(texture_Character[4]);
    SDL_DestroyTexture(texture_ChaExp[4]);
    SDL_DestroyTexture(texture_txtChooseCard2);
    SDL_DestroyTexture(texture_txtChooseCard);
    SDL_DestroyTexture(texture_ChooseBackground);
    SDL_DestroyTexture(texture_StartChallenge);
    SDL_DestroyTexture(textrue_chosen);
    SDL_DestroyTexture(texture_ChooseWarning);
    SDL_DestroyTexture(texture_round1);

    

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 0;
}