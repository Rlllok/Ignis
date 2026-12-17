#pragma once

typedef U16 Gemling_EntityKind;
enum Gemling_EntityKindEnum {
  Gemling_EntityKind_Nil,
  Gemling_EntityKind_Player,
  Gemling_EntityKind_Enemy,
  Gemling_EntityKind_Projectile,
  Gemling_EntityKind_Count,
};

typedef struct Gemling_EntityId Gemling_EntityId;
struct Gemling_EntityId {
  struct Gemling_Entity* ptr;
};


// --AlNov: Entity represents object on a scene
typedef struct Gemling_Entity Gemling_Entity;
struct Gemling_Entity {
  Gemling_EntityId id;

  Vec2F32 position;

  Gemling_EntityKind kind;
  union {
    struct {
      Gemling_CollisionShapeId collision_id;
      F32                      speed;
      F32                      reload_time;
      F32                      reload_timer;
      Gemling_EntityId         nearest_enemy_id;
    } player;

    struct {
      Gemling_CollisionShapeId collision_id;
      F32                      speed;
    } enemy;

    struct {
      Gemling_CollisionShapeId collision_id;
      Gemling_EntityKind       parent_kind;
      Vec2F32                  direction;
      F32                      speed;
      F32                      lifetime;
      F32                      timer;
    } projectile;
  };

  Gemling_Entity* next_free;
};

func Gemling_EntityId Gemling_NilEntityId();
func B32             Gemling_EntityIsNil(Gemling_EntityId  id);
func Gemling_Entity* Gemling_GetEntityPtr(Gemling_EntityId id);

#define GEMLING_ENTITY_POOL_CHUNK_SIZE 128
typedef struct Gemling_EntityPoolChunk Gemling_EntityPoolChunk;
struct Gemling_EntityPoolChunk {
  Gemling_Entity entities[GEMLING_ENTITY_POOL_CHUNK_SIZE];
  I32            length;

  Gemling_EntityPoolChunk* next;
  Gemling_EntityPoolChunk* prev;
};

typedef struct Gemling_EntityPool Gemling_EntityPool;
struct Gemling_EntityPool {
  Arena*                   arena;
  Gemling_EntityPoolChunk* first;
  Gemling_EntityPoolChunk* last;
  Gemling_Entity*          free_list;
};

func Gemling_EntityPool Gemling_CreateEntityPool();
func Gemling_EntityId   Gemling_CreateEntity(Gemling_EntityPool* pool, Gemling_Entity entity);
func void               Gemling_DestoryEntity(Gemling_EntityPool* pool, Gemling_EntityId entity_id);
