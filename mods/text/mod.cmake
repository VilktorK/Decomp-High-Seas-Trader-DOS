set(MOD_SOURCES text.cpp runs.c)
set(MOD_GAME_SOURCES hook.c painted.c)
set(MOD_HOOKS src/library/parts/p699F9.c:DrawText src/library/parts/p699F9.c:DrawTextInColor src/library/parts/p6AD8F.c:LoadLbm)
set(MOD_FONTS fonts/KottaOne-Regular.ttf=g_oldFont)
