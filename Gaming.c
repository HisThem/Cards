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



    //加载牌桌背景（为了没用的淡出效果）
    SDL_Surface *surface_background = IMG_Load("./res/Table_Background.png");
    SDL_Texture *texture_background = SDL_CreateTextureFromSurface(renderer, surface_background);
    SDL_FreeSurface(surface_background);    

    int running = 0;
    int count = 1;//待改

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
    
    //召唤物
    SDL_Surface *surface_callers[4] = {0, IMG_Load("./res/HuaHaiYue.png"), IMG_Load("./res/AoZi.png"), 0};
    SDL_Texture *texture_callers[4] = {0, SDL_CreateTextureFromSurface(renderer, surface_callers[1]), SDL_CreateTextureFromSurface(renderer, surface_callers[2]), 0};
    SDL_FreeSurface(surface_callers[4]);
    SDL_Rect rect_callers[2] = {//按顺序一共可存在2个召唤物
        {.w = 90, .h = 154, .x = 950, .y = 550},
        {.w = 90, .h = 154, .x = 1060, .y = 550}
    };

    //显示背景
    SDL_RenderCopy(renderer, texture_background, NULL, NULL);

    //开始对战
    running = 1;
    int fight;
    int exist;
     
    while(running){
        if()
    }

    SDL_RenderPresent(renderer);
    SDL_RenderClear(renderer);


    SDL_Delay(1500);


//Destroy Textures
    SDL_DestroyTexture(texture_background);
    SDL_DestroyTexture(texture_Character[4]);
    SDL_DestroyTexture(texture_ChaExp[4]);
    SDL_DestroyTexture(textrue_chosen);

//newers
    SDL_DestroyTexture(texture_callers[2]);


    

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 0;
}