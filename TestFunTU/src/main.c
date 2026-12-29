#include "../include/utils.h"
#include <stdio.h>
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>


int main()
{
  lua_State *L = luaL_newstate();
  luaL_openlibs(L);

  if (luaL_dostring(L, "print('Hello, World!')") != LUA_OK) {
    fprintf(stderr, "Error: %s\n", lua_tostring(L, -1));
    lua_pop(L, 1);
  }

  lua_close(L);

  int a = 59;
  int v = 8754;
  int result = add_numbers(a,v);
  printf("%d\n", result);
  int may, be;
  may = 390;
  be = 34;
  printf("%6.1f\n", celsius(may));
  printf("%6.1f\n", fahr(be));

  return 0;
}
