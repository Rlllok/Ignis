#pragma once

typedef U16 Gemling_EntityKind;
enum Gemling_EntityKindEnum {
  Gemling_EntityKind_None,
  Gemling_EntityKind_Player,
  Gemling_EntityKind_Enemy,
  Gemling_EntityKind_Count,
};

// --AlNov: Entity represents object on a scene
typedef struct Gemling_Entity Gemling_Entity;
struct Gemling_Entity {
  Vec2F32 position;

  Gemling_EntityKind kind;
  union {
    struct {
      F32 speed;
    } player;

    struct {
      F32 speed;
    } enemy;
  };
};
