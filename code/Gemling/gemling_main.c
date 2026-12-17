#include "base/base_include.h"
#include "os/os_include.h"
#include "rhi/rhi_include.h"
#include "draw/draw.h"

#include "base/base_include.c"
#include "os/os_include.c"
#include "rhi/rhi_include.c"
#include "draw/draw.c"

#include "gemling_physics.h"
#include "gemling_entity.h"

#include "gemling_physics.c"
#include "gemling_entity.c"

struct {
  B32 collision;
} debug_state;

#define GEMLING_MAX_ENTITY_COUNT 128

typedef struct Gemling_Level Gemling_Level;
struct Gemling_Level {
  Gemling_PhysicsWorld physics_world;
  Gemling_EntityPool   entity_pool;
  Gemling_EntityId     player_id;
};

func Gemling_EntityId
Gemling_SpawnPlayer(Gemling_Level* level) {
  Gemling_EntityId result = level->player_id;
  
  if (Gemling_EntityIsNil(level->player_id)) {
    result = Gemling_CreateEntity(&level->entity_pool, (Gemling_Entity){
      .kind = Gemling_EntityKind_Player,
      .position = MakeVec2F32(50.0f, 50.0f),
      .player = {
        .collision_id = Gemling_CreateCollisionShape(&level->physics_world, (Gemling_CollisionShape){
          .position = MakeVec2F32(50.0f, 50.0f),
          .radius = 50.0f,
        }),
        .speed = 150.0f,
        .reload_time = 1.0f,
        .reload_timer = 0.0f,
      },
    });
    level->player_id = result;
  }
  else {
    LogDebug("Player already exists\n");
  }

  return result;
}

func Gemling_EntityId
Gemling_SpawnEnemy(Gemling_Level* level) {
  Gemling_EntityId result = ZeroStruct();
  
  result = Gemling_CreateEntity(&level->entity_pool, (Gemling_Entity){
    .kind = Gemling_EntityKind_Enemy,
    .position = MakeVec2F32(300.0f, 200.0f),
    .enemy = {
      .collision_id = Gemling_CreateCollisionShape(&level->physics_world, (Gemling_CollisionShape){
        .position = MakeVec2F32(300.0f, 200.0f),
        .radius = 25.0f,
      }),
      .speed = 80.0f,
    },
  });

  return result;
}

func Gemling_EntityId
Gemling_SpawnProjectile(Gemling_Level* level, Gemling_EntityKind parent_kind, Vec2F32 start_position, Vec2F32 end_position) {
  Gemling_EntityId result = ZeroStruct();

  result = Gemling_CreateEntity(&level->entity_pool, (Gemling_Entity){
    .kind = Gemling_EntityKind_Projectile,
    .position = start_position,
    .projectile = {
      .collision_id = Gemling_CreateCollisionShape(&level->physics_world, (Gemling_CollisionShape){
        .position = start_position,
        .radius = 5.0f,
      }),
      .direction = NormalizeVec2F32(SubVec2F32(end_position, start_position)),
      .parent_kind = parent_kind,
      .speed = 70.0f,
      .lifetime = 3.0f,
      .timer = 0.0f,
    },
  });

  return result;
}

func void
Gemling_UpdateLevel(Gemling_Level* level, F32 dt) {
  if (OS_KeyPressed(OS_Key_F1)) {
    debug_state.collision = !debug_state.collision;
  }

  for (Gemling_EntityPoolChunk* chunk = level->entity_pool.first; chunk != 0; chunk = chunk->next) {
    for (I32 entity_index = 0; entity_index < chunk->length; entity_index += 1) {
      Gemling_Entity* entity = chunk->entities + entity_index;
      switch (entity->kind) {
        default: {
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

          Gemling_CollisionShape* collision_shape = Gemling_GetCollisionShapePtr(entity->player.collision_id);
          collision_shape->position = AddVec2F32(collision_shape->position, ScaleVec2F32(player_direction, entity->player.speed*dt));
          entity->position = collision_shape->position;

          if (!Gemling_EntityIsNil(entity->player.nearest_enemy_id)) {
            Gemling_Entity* nearest_enemy = Gemling_GetEntityPtr(entity->player.nearest_enemy_id);
            Vec2F32 distance_vector = SubVec2F32(nearest_enemy->position, entity->position);
            F32 range = 200.0f;
            if ((MagnitudeSquareVec2F32(distance_vector) < range*range) && entity->player.reload_timer > entity->player.reload_time) {
              Gemling_SpawnProjectile(level, Gemling_EntityKind_Player, entity->position, nearest_enemy->position);
              entity->player.reload_timer = 0.0f;
            }
          }
          else {
            entity->player.nearest_enemy_id = Gemling_NilEntityId();
          }

          entity->player.reload_timer += dt;
        } break;

        case Gemling_EntityKind_Enemy: {
          // Enemy follows player
          Gemling_Entity* player = Gemling_GetEntityPtr(level->player_id);
          Vec2F32 distance_vector = SubVec2F32(player->position, entity->position);
          Vec2F32 direction = player != 0 ? NormalizeVec2F32(distance_vector) : MakeVec2F32(0.0f, 0.0f);

          Gemling_CollisionShape* collision_shape = Gemling_GetCollisionShapePtr(entity->enemy.collision_id);
          collision_shape->position = AddVec2F32(collision_shape->position, ScaleVec2F32(direction, entity->enemy.speed*dt));
          entity->position = collision_shape->position;

          if (!Gemling_EntityIsNil(player->player.nearest_enemy_id)) {
            Gemling_Entity* nearest_enemy = Gemling_GetEntityPtr(player->player.nearest_enemy_id);
            Vec2F32 nearest_enemy_distance = SubVec2F32(nearest_enemy->position, player->position);
            if (MagnitudeSquareVec2F32(nearest_enemy_distance) > MagnitudeSquareVec2F32(distance_vector)) {
              player->player.nearest_enemy_id = entity->id;
            }
          }
          else {
            player->player.nearest_enemy_id = entity->id;
          }
        } break;

        case Gemling_EntityKind_Projectile: {
          if (entity->projectile.timer > entity->projectile.lifetime) {
            Gemling_DestroyCollisionShape(&level->physics_world, entity->projectile.collision_id);
            Gemling_DestoryEntity(&level->entity_pool, entity->id);
          }
          else {
            Gemling_CollisionShape* collision_shape = Gemling_GetCollisionShapePtr(entity->projectile.collision_id);
            collision_shape->position = AddVec2F32(entity->position, ScaleVec2F32(entity->projectile.direction, entity->projectile.speed*dt));
            entity->position = collision_shape->position;

            entity->projectile.timer += dt;
          }
        } break;
      }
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
        .clear_color = RGBAFromHex(0x56414fff),
      },
    };

    RHI_RenderPassInfo render_pass_info = {
      .render_area = MakeRectI32(0, 0, swapchain_texture.size.x, swapchain_texture.size.y),
      .color_targets = color_targets,
      .color_targets_count = ArrayLength(color_targets),
      .depth_target = 0,
    };
    RHI_BeginRenderPass(command_buffer, render_pass_info); {
      for (Gemling_EntityPoolChunk* chunk = level->entity_pool.first; chunk != 0; chunk = chunk->next) {
        for (I32 entity_index = 0; entity_index < chunk->length; entity_index += 1) {
          Gemling_Entity* entity = chunk->entities + entity_index;
          switch (entity->kind) {
            default: {
            } break;

            case Gemling_EntityKind_Player: {
              Vec2F32 size = MakeVec2F32(50.0f, 50.0f);
              RectF32 rectangle = {
                .position = SubVec2F32(entity->position, ScaleVec2F32(size, 0.5f)),
                .size = size,
              };
              // --AlNov: @TODO Radius doesn't work
              Vec4F32 radius = MakeVec4F32(10.0f, 10.0f, 10.0f, 10.0f);
              D_DrawRect(command_buffer, data_buffer, rectangle, radius, RGBAFromHex(0xe67c86ff));
            } break;

            case Gemling_EntityKind_Enemy: {
              Vec2F32 size = MakeVec2F32(25.0f, 25.0f);
              RectF32 rectangle = {
                .position = SubVec2F32(entity->position, ScaleVec2F32(size, 0.5f)),
                .size = size,
              };
              // --AlNov: @TODO Radius doesn't work
              Vec4F32 radius = MakeVec4F32(10.0f, 10.0f, 10.0f, 10.0f);
              D_DrawRect(command_buffer, data_buffer, rectangle, radius, RGBAFromHex(0xa38576ff));
            } break;

            case Gemling_EntityKind_Projectile: {
              Vec2F32 size = MakeVec2F32(5.0f, 5.0f);
              RectF32 rectangle = {
                .position = SubVec2F32(entity->position, ScaleVec2F32(size, 0.5f)),
                .size = size,
              };
              // --AlNov: @TODO Radius doesn't work
              Vec4F32 radius = MakeVec4F32(10.0f, 10.0f, 10.0f, 10.0f);
              D_DrawRect(command_buffer, data_buffer, rectangle, radius, RGBAFromHex(0xf2b9a7ff));
            } break;
          }
        }
      }

      // DEBUG Render collision
      if (debug_state.collision == 1) {
        for (Gemling_CollisionShapePoolChunk* chunk = level->physics_world.shapes_pool.first; chunk != 0; chunk = chunk->next) {
          for (I32 shape_index = 0; shape_index < chunk->length; shape_index += 1) {
            Gemling_CollisionShape* shape = chunk->shapes + shape_index;
            Vec2F32 size = MakeVec2F32(shape->radius, shape->radius);
            RectF32 rectangle = {
              .position = SubVec2F32(shape->position, ScaleVec2F32(size, 0.5f)),
              .size = size,
            };
            Vec4F32 radius = MakeVec4F32(shape->radius, shape->radius, shape->radius, shape->radius);
            radius = ScaleVec4F32(radius, 0.5f);
            D_DrawRectWithBorder(command_buffer, data_buffer, rectangle, radius, RGBAFromHex(0xff000000), 1.0f, RGBAFromHex(0xff0000ff));
          }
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
  level.physics_world = Gemling_CreatePhysicsWorld();
  level.entity_pool = Gemling_CreateEntityPool();
  Gemling_SpawnPlayer(&level);
  Gemling_SpawnEnemy(&level);
  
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

  Gemling_DestroyPhysicsWorld(&level.physics_world);
}
