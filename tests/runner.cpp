extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
}
#include <iostream>
int main(int argc,char** argv) {
    if(argc!=2) return 1;
    auto* L=luaL_newstate(); if(!L) return 1; luaL_openlibs(L);
    int result=luaL_dofile(L,argv[1]);
    if(result!=LUA_OK) std::cerr<<lua_tostring(L,-1)<<'\n';
    lua_close(L); return result==LUA_OK?0:1;
}
