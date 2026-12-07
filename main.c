#include "raylib.h"
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
#include <stdio.h>

typedef struct {
Camera3D camera;
lua_State *lua;
} Engine;

int lua_draw_line(lua_State *L)
{
Vector3 start = {
luaL_checknumber(L,1),
luaL_checknumber(L,2),
luaL_checknumber(L,3)
};
Vector3 end = {
luaL_checknumber(L,4),
luaL_checknumber(L,5),
luaL_checknumber(L,6)
};
DrawLine3D(start, end, WHITE);
return 0;
}

int lua_camera_position(lua_State *L)
{
Engine *engine = lua_touserdata(L, lua_upvalueindex(1));
engine->camera.position = (Vector3){
luaL_checknumber(L,1),
luaL_checknumber(L,2),
luaL_checknumber(L,3)
};
return 0;
}

int lua_camera_target(lua_State *L)
{
Engine *engine = lua_touserdata(L, lua_upvalueindex(1));
engine->camera.target = (Vector3){
luaL_checknumber(L,1),
luaL_checknumber(L,2),
luaL_checknumber(L,3)
};
return 0;
}

int lua_camera_fov(lua_State *L)
{
Engine *engine = lua_touserdata(L, lua_upvalueindex(1));
float fov = luaL_checknumber(L,1);

if(fov < 1.0f || fov > 179.0f){
return luaL_error(L, "Invalid camera FOV");
}

engine->camera.fovy = fov;
return 0;
}

void lua_register_engine(Engine *engine)
{
lua_State *L = engine->lua;

lua_newtable(L);
lua_pushcfunction(L, lua_draw_line);
lua_setfield(L, -2, "draw_line");
lua_setglobal(L, "graphics");

lua_newtable(L);

lua_pushlightuserdata(L, engine);
lua_pushcclosure(L, lua_camera_position, 1);
lua_setfield(L, -2, "set_position");

lua_pushlightuserdata(L, engine);
lua_pushcclosure(L, lua_camera_target, 1);
lua_setfield(L, -2, "set_target");

lua_pushlightuserdata(L, engine);
lua_pushcclosure(L, lua_camera_fov, 1);
lua_setfield(L, -2, "set_fov");

lua_setglobal(L, "camera");
}

void lua_update(lua_State *L, float dt)
{
lua_getglobal(L, "update");
if(lua_isfunction(L, -1)){
lua_pushnumber(L, dt);
if(lua_pcall(L, 1, 0, 0) != LUA_OK){
fprintf(stderr, "Lua update error: %s\n", lua_tostring(L, -1));
lua_pop(L, 1);
}
}else{
lua_pop(L, 1);
}
}

void lua_draw(lua_State *L)
{
lua_getglobal(L, "draw");
if(lua_isfunction(L, -1)){
if(lua_pcall(L, 0, 0, 0) != LUA_OK){
fprintf(stderr, "Lua draw error: %s\n", lua_tostring(L, -1));
lua_pop(L, 1);
}
}else{
lua_pop(L, 1);
}
}

int main(void)
{
InitWindow(800, 600, "TCSG");
SetTargetFPS(60);

Engine engine = { 0 };

engine.camera.position = (Vector3){ 0.0f, 10.0f, 20.0f };
engine.camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
engine.camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
engine.camera.fovy = 45.0f;
engine.camera.projection = CAMERA_PERSPECTIVE;

engine.lua = luaL_newstate();
if(engine.lua == NULL){
CloseWindow();
return 1;
}

luaL_openlibs(engine.lua);
lua_register_engine(&engine);

if(luaL_dofile(engine.lua, "my.lua") != LUA_OK){
fprintf(stderr, "Lua error: %s\n", lua_tostring(engine.lua, -1));
lua_pop(engine.lua, 1);
lua_close(engine.lua);
CloseWindow();
return 1;
}

while(!WindowShouldClose()){
float dt = GetFrameTime();

lua_update(engine.lua, dt);

BeginDrawing();
ClearBackground(BLACK);
BeginMode3D(engine.camera);
lua_draw(engine.lua);
EndMode3D();
EndDrawing();
}

lua_close(engine.lua);
CloseWindow();
return 0;
}