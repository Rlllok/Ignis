#include "os_win32_audio.h"

func void
OS_PrintAvailableAudioDevices(Arena* arena) {
}

func DWORD CALLBACK
_OS_AudioThreadProc(LPVOID arg) {
  OS_AudioDevice* device = (OS_AudioDevice*)arg;

  IAudioRenderClient* render_client = 0;
  HRESULT hresult = device->client->lpVtbl->GetService(device->client, &IID_IAudioRenderClient, (LPVOID*)(&render_client));
  Assert(hresult == S_OK);

  U32 buffer_num_samples = 0;
  hresult = device->client->lpVtbl->GetBufferSize(device->client, &buffer_num_samples);
  Assert(hresult == S_OK);

  hresult = device->client->lpVtbl->Start(device->client);
  Assert(hresult == S_OK);

  F32 playback_time = 0.0f;
  F32 tone_hz = 440.0f;
  F32 volume = 0.3f;

  while (true) {
    U32 buffer_padding = 0;
    hresult = device->client->lpVtbl->GetCurrentPadding(device->client, &buffer_padding);
    Assert (hresult == S_OK);

    U32 sound_buffer_latency = buffer_num_samples / 50;
    U32 num_frames_to_write = sound_buffer_latency - buffer_padding;

    F32* buffer = 0;
    hresult = render_client->lpVtbl->GetBuffer(render_client, num_frames_to_write, (BYTE**)(&buffer));
    Assert(hresult == S_OK);

    for (I32 frame_index = 0; frame_index < num_frames_to_write; frame_index += 1) {
      F32 amplitude = sinf(playback_time*2*PI*tone_hz);
      *buffer = amplitude*volume;
      buffer += 1;
      *buffer = amplitude*volume;
      buffer += 1;

      playback_time += 1.0f / device->format.nSamplesPerSec;
    }

    hresult = render_client->lpVtbl->ReleaseBuffer(render_client, num_frames_to_write, 0);
    Assert(hresult == S_OK);
  }

  device->client->lpVtbl->Stop(device->client);
  render_client->lpVtbl->Release(render_client);
}

func OS_AudioDevice*
OS_CreateAudioDevice(Arena* arena) {
  OS_AudioDevice* result = (OS_AudioDevice*)PushArena(arena, sizeof(OS_AudioDevice));
  *result = (OS_AudioDevice)ZeroStruct();
  result->header.channels_count = 2;
  result->header.sample_rate = 48000.0f;
  result->header.samples_count = 2048;
  result->header.buffers[0] = (F32*)PushArena(arena, result->header.samples_count*sizeof(F32));
  result->header.buffers[1] = (F32*)PushArena(arena, result->header.samples_count*sizeof(F32));

  HRESULT hresult = CoInitializeEx(0, COINIT_SPEED_OVER_MEMORY);
  Assert(hresult == S_OK);

  IMMDeviceEnumerator* device_enumerator = 0;
  hresult = CoCreateInstance(&CLSID_MMDeviceEnumerator, 0, CLSCTX_ALL, &IID_IMMDeviceEnumerator, (LPVOID*)(&device_enumerator));
  Assert(hresult == S_OK);

  hresult = device_enumerator->lpVtbl->GetDefaultAudioEndpoint(device_enumerator, eRender, eConsole, &result->device);
  Assert(hresult == S_OK);

  device_enumerator->lpVtbl->Release(device_enumerator);

  hresult = result->device->lpVtbl->Activate(result->device, &IID_IAudioClient2, CLSCTX_ALL, 0, (LPVOID*)(&result->client));
  Assert(hresult == S_OK);

  result->device->lpVtbl->Release(result->device);

  WAVEFORMATEX mix_format = ZeroStruct();
  mix_format.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
  mix_format.nChannels = 2;
  mix_format.nSamplesPerSec = 44100;
  mix_format.wBitsPerSample = 32;
  mix_format.nBlockAlign = mix_format.nChannels*(mix_format.wBitsPerSample / 8);
  mix_format.nAvgBytesPerSec = mix_format.nSamplesPerSec*mix_format.nBlockAlign;
  mix_format.cbSize = 0;

  result->format = mix_format;

  I64 reference_time_per_sec = 10000000;
  REFERENCE_TIME requested_sound_buffer_duration = reference_time_per_sec*2;
  DWORD init_stream_flags = (AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM | AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY);
  hresult = result->client->lpVtbl->Initialize(result->client, AUDCLNT_SHAREMODE_SHARED, init_stream_flags, requested_sound_buffer_duration, 0, &mix_format, 0);
  Assert(hresult == S_OK);

  result->thread = CreateThread(0, 0, &_OS_AudioThreadProc, result, 0, 0);

  return result;
}

func void
OS_AudioDevicePlay(OS_AudioDevice* device) {
  // --AlNov: @TODO
}

func void
OS_AudioDeviceStop(OS_AudioDevice* device) {
  // --AlNov: @TODO
}
