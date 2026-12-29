set(MOD_SOURCES audio.cpp synth.c)
set(MOD_GAME_SOURCES hook.c)
set(MOD_HOOKS src/sound/fm/fm_channel.c:FmChannelMessage src/sound/fm/fm_synth.c:FmFill)
