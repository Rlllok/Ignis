#pragma once

#include "audio_loader.h"

typedef struct AU_Sound AU_Sound;
struct AU_Sound {
  F32  sample_rate;
  I32  samples_count;
  F32* samples[2]; // Left and Right channels
};

func AU_Sound AU_LoadSoundFromWAV(Arena* arena, Str8 file_path);

typedef struct AU_PlayerEntry AU_PlayerEntry;
struct AU_PlayerEntry {
  AU_Sound* sound;
  F32       volume;
  F32       cursor;
  B32       looped;
};

typedef struct AU_PlayerEntriesChunk AU_PlayerEntriesChunk;
struct AU_PlayerEntriesChunk {
  AU_PlayerEntry* entries;
  U32             length;
  U32             capacity;

  AU_PlayerEntriesChunk* next;
  AU_PlayerEntriesChunk* prev;
};

typedef struct AU_Player AU_Player;
struct AU_Player {
  AU_PlayerEntriesChunk* first_chunk;
  AU_PlayerEntriesChunk* last_chunk;

  F32 volume;
};

func AU_Player AU_CreatePlayer(F32 volume);

typedef struct AU_SoundPlayInfo AU_SoundPlayInfo;
struct AU_SoundPlayInfo {
  AU_Sound* sound;
  F32       volume;
  B32       looped;
};
func void AU_PlaySound(AU_Player* player, AU_SoundPlayInfo* info);

struct {
  B32 initialized;

  Arena*          arena;
  OS_AudioDevice* device;
  AU_Player       test_player;
} au_context;

func void AU_Init();
func void AU_Shutdown();

