#include "base/base_include.h"
#include "os/os_include.h"
#include "rhi/rhi_include.h"
#include "draw/draw.h"

#include "base/base_include.c"
#include "os/os_include.c"
#include "rhi/rhi_include.c"
#include "draw/draw.c"

#include "gemling_entity.h"

#define GEMLING_MAX_ENTITY_COUNT 128

typedef struct Gemling_Level Gemling_Level;
struct Gemling_Level {
  Gemling_Entity entities[GEMLING_MAX_ENTITY_COUNT];
  I32    entities_count;
};

func void
Gemling_UpdateLevel(Gemling_Level* level, F32 dt) {
  for (I32 entity_index = 0; entity_index < level->entities_count; entity_index += 1) {
    Gemling_Entity* entity = level->entities + entity_index;
    switch (entity->kind) {
      default: {
        LogDebug("Update for EntityKind_%i not defined\n", entity->kind);
      } break;

      case Gemling_EntityKind_Player: {
        Vec2F32 player_direction = MakeVec2F32(0.0f, 0.0f);
        if (OS_KeyDown(OS_Key_W)) {
          player_direction.y = -1.0f;
        }
        if (OS_KeyDown(OS_Key_S)) {
          player_direction.y = 1.0f;
        }
        if (OS_KeyDown(OS_Key_D)) {
          player_direction.x = 1.0f;
        }
        if (OS_KeyDown(OS_Key_A)) {
          player_direction.x = -1.0f;
        }
        player_direction = NormalizeVec2F32(player_direction);
        entity->position = AddVec2F32(entity->position, ScaleVec2F32(player_direction, entity->player.speed*dt));
      } break;
    }
  }
}

func void
Gemling_RenderLevel(RHI_CommandBuffer command_buffer, RHI_Buffer data_buffer, Gemling_Level* level, F32 dt) {
  RHI_BeginCommandBuffer(command_buffer); {
    RHI_Texture swapchain_texture = RHI_AcquireSwapchainTexture(command_buffer);
    RHI_ColorTarget color_targets[] = {
      {
        .texture = swapchain_texture,
        .load_operation = RHI_AttachmentLoadOperation_Clear,
        .store_operation = RHI_AttachmentStoreOperation_Store,
        .clear_color = RGBAFromHex(0x00000000),
      },
    };

    RHI_RenderPassInfo render_pass_info = {
      .render_area = MakeRectI32(0, 0, swapchain_texture.size.x, swapchain_texture.size.y),
      .color_targets = color_targets,
      .color_targets_count = ArrayLength(color_targets),
      .depth_target = 0,
    };
    RHI_BeginRenderPass(command_buffer, render_pass_info); {
      for (I32 entity_index = 0; entity_index < level->entities_count; entity_index += 1) {
        Gemling_Entity* entity = level->entities + entity_index;
        switch (entity->kind) {
          default: {
            LogDebug("Render for EntityKind_%i not defined\n", entity->kind);
          } break;

          case Gemling_EntityKind_Player: {
            RectF32 rectangle = {
              .position = entity->position,
              .size = MakeVec2F32(50.0f, 50.0f),
            };
            // --AlNov: @TODO Radius doesn't work
            Vec4F32 radius = MakeVec4F32(10.0f, 10.0f, 10.0f, 10.0f);
            D_DrawRect(command_buffer, data_buffer, rectangle, radius, RGBAFromHex(0xff0000ff));
          } break;
        }
      }
    }
    RHI_EndRenderPass(command_buffer);
    
    RHI_Present(command_buffer);
  }
  RHI_EndCommandBuffer(command_buffer);

  RHI_SubmitCommandBuffer(command_buffer, 0, 0, 0, 0);
}

I32 main() {
  OS_Init(Megabytes(16));

  OS_Window* window = OS_CreateWindow(Str8C("Gemling"), MakeVec2U32(1280, 720));
  OS_ShowWindow(window);

  RHI_Init(window);
  RHI_CommandBuffer command_buffer = RHI_GetCommandBuffer();
  RHI_Buffer data_buffer = RHI_CreateBuffer(Str8C("Gemling_DataBuffer"), Megabytes(64), RHI_BufferUsageFlag_Storage|RHI_BufferUsageFlag_Address, RHI_BufferPropertyFlag_HostCoherent|RHI_BufferPropertyFlag_HostVisible);

  D_Init(Megabytes(16));

  Gemling_Level level = ZeroStruct();
  Gemling_Entity* player_entity = level.entities;
  player_entity->kind = Gemling_EntityKind_Player;
  player_entity->position = MakeVec2F32(50.0f, 50.0f);
  player_entity->player.speed = 150.0f;
  level.entities_count = 1;
  
  U64 start_timestamp = OS_GetTimeTicks();
  B32 finished = 0;
  while (!finished) {
    U64 end_timestamp = OS_GetTimeTicks();
    F32 dt = (F32)(end_timestamp - start_timestamp)*0.001f;
    start_timestamp = end_timestamp;

    OS_DispatchEvents(window);
    
    if (OS_KeyPressed(OS_Key_Esc)) {
      finished = 1;
    }

    Gemling_UpdateLevel(&level, dt);
    Gemling_RenderLevel(command_buffer, data_buffer, &level, dt);
  }
}
