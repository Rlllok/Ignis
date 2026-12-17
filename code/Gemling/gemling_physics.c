#include "gemling_physics.h"


func Gemling_CollisionShapeId
Gemling_CollisionShapeNilId() {
  Gemling_CollisionShapeId result = ZeroStruct();
  return result;
}

func B32
Gemling_CollsionShapeIsNil(Gemling_CollisionShapeId id) {
  return id.ptr == 0;
}

func Gemling_CollisionShape*
Gemling_GetCollisionShapePtr(Gemling_CollisionShapeId id) {
  return id.ptr;
}

func Gemling_PhysicsWorld
Gemling_CreatePhysicsWorld() {
  Gemling_PhysicsWorld result = ZeroStruct();
  result.arena = AllocateArena(Gigabytes(1), Kilobytes(64));
  Gemling_CollisionShapePoolChunk* new_chunk = (Gemling_CollisionShapePoolChunk*)PushArena(result.arena, sizeof(Gemling_CollisionShapePoolChunk));
  DllPushBack(result.shapes_pool.first, result.shapes_pool.last, new_chunk);
  
  return result;
}

func void
Gemling_DestroyPhysicsWorld(Gemling_PhysicsWorld* world) {
  FreeArena(world->arena);
  world->arena = 0;
  world->shapes_pool = (Gemling_CollisionShapePool)ZeroStruct();
}

func Gemling_CollisionShapeId
Gemling_CreateCollisionShape(Gemling_PhysicsWorld* world, Gemling_CollisionShape shape) {
  Gemling_CollisionShapeId result = Gemling_CollisionShapeNilId();

  if (world->shapes_pool.free_stack) {
    result.ptr = world->shapes_pool.free_stack;
    StackPop_Next(world->shapes_pool.free_stack, next_free);
  }
  else {
    for (Gemling_CollisionShapePoolChunk* chunk = world->shapes_pool.first; chunk != 0; chunk = chunk->next) {
      if (chunk->length < GEMLING_COLLISION_SHAPE_POOL_CHUNK_SIZE) {
        result.ptr = chunk->shapes + chunk->length;
        chunk->length += 1;
        break;
      }
    }
  }

  if (result.ptr == 0) {
    Gemling_CollisionShapePoolChunk* new_chunk = (Gemling_CollisionShapePoolChunk*)PushArena(world->arena, sizeof(Gemling_CollisionShapePoolChunk));
    result.ptr = new_chunk->shapes;
    new_chunk->length = 1;
    DllPushBack(world->shapes_pool.first, world->shapes_pool.last, new_chunk);
  }

  shape.id.ptr = result.ptr;
  *result.ptr = shape;

  LogDebug("CollisionShape created.\n");

  return result;
}

func void
Gemling_DestroyCollisionShape(Gemling_PhysicsWorld* world, Gemling_CollisionShapeId shape_id) {
  Gemling_CollisionShape* shape = Gemling_GetCollisionShapePtr(shape_id);
  *shape = (Gemling_CollisionShape)ZeroStruct();
  StackPush_Next(world->shapes_pool.free_stack, shape, next_free);
}
