#include "gemling_entity.h"

func Gemling_EntityId
Gemling_NilEntityId() {
  Gemling_EntityId result = ZeroStruct();
  return result;
}

func B32
Gemling_EntityIsNil(Gemling_EntityId id) {
  B32 result = 0;
  if (id.ptr == 0 || id.ptr->kind == Gemling_EntityKind_Nil) {
    result = 1;
  }
  return result;
}

func Gemling_EntityPool
Gemling_CreateEntityPool() {
  Gemling_EntityPool result = ZeroStruct();
  result.arena = AllocateArena(Gigabytes(1), Kilobytes(64));
  Gemling_EntityPoolChunk* new_chunk = (Gemling_EntityPoolChunk*)PushArena(result.arena, sizeof(Gemling_EntityPoolChunk));
  *new_chunk = (Gemling_EntityPoolChunk)ZeroStruct();
  DllPushBack(result.first, result.last, new_chunk);

  return result;
}

func Gemling_Entity*
Gemling_GetEntityPtr(Gemling_EntityId id) {
  return id.ptr;
}

func Gemling_EntityId
Gemling_CreateEntity(Gemling_EntityPool* pool, Gemling_Entity entity) {
  Gemling_EntityId result = ZeroStruct();

  if (pool->free_list) {
    result.ptr = pool->free_list;
    StackPop_Next(pool->free_list, next_free);
    LogDebug("New entity created from free list.\n");
  }
  else {
    for (Gemling_EntityPoolChunk* chunk = pool->first; chunk != 0; chunk = chunk->next) {
      if (chunk->length < GEMLING_ENTITY_POOL_CHUNK_SIZE) {
        result.ptr = chunk->entities + chunk->length;
        chunk->length += 1;
        LogDebug("New entity created from pool's chunk.\n");
      }
    }

    if (result.ptr == 0) {
      Gemling_EntityPoolChunk* new_chunk = (Gemling_EntityPoolChunk*)PushArena(pool->arena, sizeof(Gemling_EntityPoolChunk));
      *new_chunk = (Gemling_EntityPoolChunk)ZeroStruct();
      DllPushBack(pool->first, pool->last, new_chunk);
      result.ptr = new_chunk->entities;
      new_chunk->length = 1;
      LogDebug("New pool's chunk allocated.\n");
    }
  }

  entity.id = result;
  *result.ptr = entity;

  return result;
}

func void
Gemling_DestoryEntity(Gemling_EntityPool* pool, Gemling_EntityId entity_id) {
  Assert(!Gemling_EntityIsNil(entity_id));

  Gemling_Entity* entity = Gemling_GetEntityPtr(entity_id);
  *entity = (Gemling_Entity)ZeroStruct();
  StackPush_Next(pool->free_list, entity, next_free);
}
