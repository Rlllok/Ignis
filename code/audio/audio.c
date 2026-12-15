#include "audio.h"

#include "audio_loader.c"

func void
AU_WriteCallback(F32* channels, I32 channels_count, I32 channels_length, F32 sample_rate, I32 samples_count) {
  AU_Player* player = &au_context.test_player;

  Assert(samples_count % 4 == 0);

  I32 num_iterations = samples_count / 4;

  if (samples_count > 0) {
    F32* channel0 = (channels + (0*channels_length));
    F32* channel1 = (channels + (1*channels_length));

    F32x4 zero = MakeF32x4(0.0f, 0.0f, 0.0f, 0.0f);
    for (I32 index = 0; index < num_iterations; index += 1) {
      for (I32 channel_index = 0; channel_index < channels_count; channel_index += 1) {
        F32* output_address = (channels + (channel_index*channels_length)) + index*4;
        F32x4ToArray(output_address, zero);
      }
    }

    for (AU_PlayerEntriesChunk* chunk = player->first_chunk; chunk != 0; chunk = chunk->next) {
      I32 entry_index = 0;
      while (entry_index < chunk->length) {
        AU_PlayerEntry* entry = chunk->entries + entry_index;
        I32 num_samples_to_write = Clamp(entry->sound->samples_count - (I32)entry->cursor, 0, samples_count);

        if (num_samples_to_write > 0) {
          F32 step = entry->sound->sample_rate / sample_rate;
          I32 simd_iterations_count = (I32)(num_samples_to_write/4);
          I32 output_index = 0;
          for (I32 iteration_index = 0; iteration_index < simd_iterations_count; iteration_index += 1) {
            I32 sample_index = (I32)entry->cursor;
            if (sample_index + 4 >= entry->sound->samples_count) {
              break;
            }
            F32 t = entry->cursor - (F32)sample_index;
            F32x4 simd_t = MakeF32x4(t, t + step, t + step*2, t + step*3);

            F32 volume = entry->volume*player->volume;
            F32x4 simd_volume = MakeF32x4(volume, volume, volume, volume);

            for (I32 channel_index = 0; channel_index < channels_count; channel_index += 1) {
              F32* output_address = (channels + (channel_index*channels_length)) + output_index;
              F32x4 simd_a = F32x4FromArray(entry->sound->samples[channel_index] + sample_index);
              F32x4 simd_b = F32x4FromArray(entry->sound->samples[channel_index] + sample_index + 1);
              F32x4 simd_b_minus_a = SubF32x4(simd_b, simd_a);
              F32x4 simd_result = AddF32x4(F32x4FromArray(output_address), AddF32x4(MulF32x4(simd_b_minus_a, simd_t), simd_a));
              F32x4ToArray(output_address, simd_result);
            }

            entry->cursor += step*4;
            output_index += 4;
          }

          // Mix samples outside of SIMD window
          #if 1
          while (output_index < num_samples_to_write) {
            I32 sample_index = (I32)entry->cursor;
            // --AlNov: @TODO @NOTE
            // For some reason there are cracking sound if don't substract 1 from number of samples to iterate.
            if (sample_index >= entry->sound->samples_count - 1) {
              break;
            }
            F32 t = entry->cursor - (F32)sample_index;

            F32 volume = entry->volume*player->volume;

            for (I32 channel_index = 0; channel_index < channels_count; channel_index += 1) {
              F32 sample_a = entry->sound->samples[channel_index][sample_index];
              F32 sample_b = entry->sound->samples[channel_index][sample_index + 1];
              F32* output_address = (channels + (channel_index*channels_length)) + output_index;
              *output_address += Lerp(sample_a, sample_b, t)*volume;
            }

            entry->cursor += step;
            output_index += 1;
          }
          #endif
        }
        else {
          if (entry->looped) {
            entry->cursor = 0;
          }
          else {
            if (chunk->length != 0) {
              *entry = chunk->entries[chunk->length - 1];
              chunk->length -= 1;
              entry_index -= 1;
            }
          }
        }

        entry_index += 1;
      }
    }
  }
}

func void
AU_Init() {
  au_context.arena = AllocateArena(Gigabytes(2), Kilobytes(32));
  OS_AudioDeviceCreateInfo info = {
    .sample_rate = 48000,
    .WriteCallback = AU_WriteCallback,
  };
  au_context.device = OS_CreateAudioDevice(au_context.arena, &info);
  OS_AudioDevicePlay(au_context.device);
}

func void
AU_Shutdown() {
  // @TODO
}

func AU_Sound
AU_LoadSoundFromWAV(Arena* arena, Str8 file_path) {
  AU_Sound result = ZeroStruct();

  ScratchArena scratch = BeginScratchArena(au_context.arena); {
    AU_WaveFile wav = AU_LoadWaveFile(scratch.arena, file_path);
    result.sample_rate = wav.sample_rate;
    result.samples_count = wav.samples_count;
    result.samples[0] = (F32*)PushArena(arena, sizeof(F32)*result.samples_count);
    memcpy(result.samples[0], wav.samples[0], sizeof(F32)*result.samples_count);
    result.samples[1] = (F32*)PushArena(arena, sizeof(F32)*result.samples_count);
    memcpy(result.samples[1], wav.samples[1], sizeof(F32)*result.samples_count);

    LogDebug("Loaded Audio %s\n", CFromStr8(file_path));
  }
  EndScratchArena(scratch);

  return result;
}

func AU_PlayerEntriesChunk*
AU_AllocatePlayerEntriesChunk(Arena* arena, AU_Player* player, U32 capacity) {
  AU_PlayerEntriesChunk* result = (AU_PlayerEntriesChunk*)PushArena(au_context.arena, sizeof(AU_PlayerEntriesChunk));
  result->entries = (AU_PlayerEntry*)PushArena(au_context.arena, capacity*sizeof(AU_PlayerEntry));
  result->length = 0;
  result->capacity = capacity;
  return result;
}

func AU_Player
AU_CreatePlayer(F32 volume) {
  AU_Player result = ZeroStruct();
  result.volume = Clamp(volume, 0.0f, 1.0f);

  AU_PlayerEntriesChunk* chunk = AU_AllocatePlayerEntriesChunk(au_context.arena, &result, 256);
  DllPushBack(result.first_chunk, result.last_chunk, chunk);

  au_context.test_player = result;

  return au_context.test_player;
}

func void
AU_PlaySound(AU_Player* player, AU_SoundPlayInfo* info) {
  AU_PlayerEntry* entry = 0;

  for (AU_PlayerEntriesChunk* chunk = player->first_chunk; chunk != 0; chunk = chunk->next) {
    if (chunk->length < chunk->capacity) {
      entry = chunk->entries + chunk->length;
      chunk->length += 1;
      break;
    }
  }

  if (entry != 0) {
    *entry = (AU_PlayerEntry)ZeroStruct();
  }
  else {
    AU_PlayerEntriesChunk* chunk = AU_AllocatePlayerEntriesChunk(au_context.arena, player, 256);
    entry = chunk->entries + chunk->length;
    chunk->length += 1;

    DllPushBack(player->first_chunk, player->last_chunk, chunk);
  }

  entry->sound = info->sound;
  entry->volume = info->volume;
  entry->looped = info->looped;
}
