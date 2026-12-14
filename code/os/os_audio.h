#pragma once

#define OS_Audio_MaxChannelsCount 2

// --AlNov: channels is array[Channel][sample]
typedef void (*OS_AudioDeviceCallback)(F32* channels, I32 channels_count, I32 channels_length, F32 sample_rate, I32 samples_count);

typedef struct OS_AudioDeviceHeader OS_AudioDeviceHeader;
struct OS_AudioDeviceHeader {
  U32                    channels_count;
  F32                    sample_rate;
  U32                    samples_count;
  OS_AudioDeviceCallback WriteCallback;
};
typedef struct OS_AudioDevice OS_AudioDevice;

func void OS_PrintAvailableAudioDevices(Arena* arena);

typedef struct OS_AudioDeviceCreateInfo OS_AudioDeviceCreateInfo;
struct OS_AudioDeviceCreateInfo {
  F32                    sample_rate;
  OS_AudioDeviceCallback WriteCallback;
};
func OS_AudioDevice* OS_CreateAudioDevice(Arena* arena, OS_AudioDeviceCreateInfo* info);
func void OS_AudioDevicePlay(OS_AudioDevice* device);
func void OS_AudioDeviceStop(OS_AudioDevice* device);
