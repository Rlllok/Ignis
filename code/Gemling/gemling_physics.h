#pragma once

typedef struct Gemling_CollisionShapeId Gemling_CollisionShapeId;
struct Gemling_CollisionShapeId {
  struct Gemling_CollisionShape* ptr;
};

func Gemling_CollisionShapeId Gemling_CollisionShapeNilId();
func B32 Gemling_CollsionShapeIsNil(Gemling_CollisionShapeId id);

typedef struct Gemling_CollisionShape Gemling_CollisionShape;
struct Gemling_CollisionShape {
  Gemling_CollisionShapeId id;

  Vec2F32 position;
  F32     radius;

  Gemling_CollisionShape* next_free;
};

func Gemling_CollisionShape* Gemling_GetCollisionShapePtr(Gemling_CollisionShapeId id);

#define GEMLING_COLLISION_SHAPE_POOL_CHUNK_SIZE 128
typedef struct Gemling_CollisionShapePoolChunk Gemling_CollisionShapePoolChunk;
struct Gemling_CollisionShapePoolChunk {
  Gemling_CollisionShape shapes[GEMLING_COLLISION_SHAPE_POOL_CHUNK_SIZE];
  I32                           length;

  Gemling_CollisionShapePoolChunk* next;
  Gemling_CollisionShapePoolChunk* prev;
};

typedef struct Gemling_CollisionShapePool Gemling_CollisionShapePool;
struct Gemling_CollisionShapePool {
  Gemling_CollisionShapePoolChunk* first;
  Gemling_CollisionShapePoolChunk* last;

  Gemling_CollisionShape* free_stack;
};

typedef struct Gemling_PhysicsWorld Gemling_PhysicsWorld;
struct Gemling_PhysicsWorld {
  Arena*                     arena;
  Gemling_CollisionShapePool shapes_pool;
};

func Gemling_PhysicsWorld Gemling_CreatePhysicsWorld();
func void                 Gemling_DestroyPhysicsWorld(Gemling_PhysicsWorld* world);


func Gemling_CollisionShapeId Gemling_CreateCollisionShape(Gemling_PhysicsWorld* world, Gemling_CollisionShape shape);
func void                     Gemling_DestroyCollisionShape(Gemling_PhysicsWorld* world, Gemling_CollisionShapeId shape_id);
