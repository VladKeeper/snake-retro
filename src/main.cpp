#include <SDL.h>
extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
}
#include <iostream>
#include <string>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

// C++ owns the window and input; Lua owns the game state.
lua_State* L = nullptr;
SDL_Window* window = nullptr;
SDL_Renderer* renderer = nullptr;
std::string key;
Uint32 last = 0;
bool running = true;
constexpr int tile = 28;

bool call(int args, int results) {
    if (lua_pcall(L, args, results, 0) == LUA_OK) return true;
    std::cerr << lua_tostring(L, -1) << '\n';
    lua_pop(L, 1); running = false; return false;
}
int number(const char* name) {
    lua_getglobal(L, name);
    int n = static_cast<int>(lua_tointeger(L, -1));
    lua_pop(L, 1); return n;
}
int cell(int x, int y) {
    lua_getglobal(L, "cell"); lua_pushinteger(L,x); lua_pushinteger(L,y);
    if (!call(2,1)) return 0;
    int n=static_cast<int>(lua_tointeger(L,-1)); lua_pop(L,1); return n;
}
void frame() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type==SDL_QUIT) running=false;
        if (event.type==SDL_KEYDOWN) {
            switch(event.key.keysym.sym) {
                case SDLK_ESCAPE: running=false; break;
                case SDLK_UP: key="up"; break;
                case SDLK_DOWN: key="down"; break;
                case SDLK_LEFT: key="left"; break;
                case SDLK_RIGHT: key="right"; break;
                case SDLK_r: key="r"; break;
            }
        }
    }
    if (!running) {
#ifdef __EMSCRIPTEN__
        emscripten_cancel_main_loop();
#endif
        return;
    }
    Uint32 now=SDL_GetTicks();
    if (now-last>=150) {
        lua_getglobal(L,"step"); lua_pushstring(L,key.c_str()); call(1,0);
        key.clear(); last=now;
    }
    int status=number("status"), score=number("score");
    std::string title="Snake | Score: "+std::to_string(score)+(status==1?" | Game over - R":status==2?" | You win - R":" | Arrows / R");
    SDL_SetWindowTitle(window,title.c_str());
#ifdef __EMSCRIPTEN__
    EM_ASM({ document.title=UTF8ToString($0); var e=document.getElementById('status'); if(e)e.textContent=document.title; },title.c_str());
#endif
    SDL_SetRenderDrawColor(renderer, status==1?80:18,24,32,255); SDL_RenderClear(renderer);
    const Uint8 colors[4][3]={{35,45,55},{40,180,90},{150,240,100},{240,70,70}};
    int w=number("W"),h=number("H");
    for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
        int c=cell(x,y); SDL_SetRenderDrawColor(renderer,colors[c][0],colors[c][1],colors[c][2],255);
        SDL_Rect rect{x*tile+1,y*tile+1,tile-2,tile-2}; SDL_RenderFillRect(renderer,&rect);
    }
    SDL_RenderPresent(renderer);
}
int main(int argc,char** argv) {
    L=luaL_newstate(); if(!L) return 1; luaL_openlibs(L);
    if(luaL_dofile(L,argc>1?argv[1]:"scripts/snake.lua")!=LUA_OK) {
        std::cerr<<lua_tostring(L,-1)<<'\n'; lua_close(L); return 1;
    }
    if(SDL_Init(SDL_INIT_VIDEO)!=0) { std::cerr<<SDL_GetError(); lua_close(L); return 1; }
    window=SDL_CreateWindow("Snake",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,number("W")*tile,number("H")*tile,0);
    if(window) renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
    if(!renderer) { std::cerr<<SDL_GetError(); if(window) SDL_DestroyWindow(window); SDL_Quit(); lua_close(L); return 1; }
#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(frame,0,1);
#else
    while(running) { frame(); SDL_Delay(16); }
#endif
    SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window); SDL_Quit(); lua_close(L); return 0;
}
