#pragma once

#include "types.h"

class CInputStream;
class COutputStream;

namespace NCollisionMaterial {
// UnionWith takes the other's for none. The orientations' names are guesses from NCollisionUtils::is_floor and its
// siblings.
enum ECollisionOrientation { kCO_None = -1, kCO_Floor, kCO_Ceiling, kCO_Wall, kCO_Any };
// What the player's feet and the morph ball do on them gives the two materials' names.
enum EMaterialType { kMT_None = -1, kMT_Ice = 8, kMT_MudSlow = 15, kMT_Phazon = 17 };
enum EWorldType { kWT_None = -1 };
enum ECollisionBehavior : uint; // the bits of CCollisionBehaviorList
// Bits. What SetCanInteractWith... change gives the names of three; the others are guesses.
enum ECollisionFilter : uint { kCF_AI = 0x2000, kCF_Unknown4000 = 0x4000, kCF_Player = 0x8000, kCF_Projectile = 0x10000, kCF_AllInteraction = 0x3e000 };
} // namespace NCollisionMaterial

// Sets of bits, whose meaning isn't known yet.
class CCollisionBehaviorList {
public:
  inline explicit CCollisionBehaviorList(uint value) : mValue(value) {}
  CCollisionBehaviorList(CInputStream& in);
  void PutTo(COutputStream& out) const;
  inline uint GetValue() const { return mValue; }

private:
  uint mValue;
};
class CCollisionFilterList {
public:
  inline explicit CCollisionFilterList(uint value) : mValue(value) {}
  CCollisionFilterList(CInputStream& in);
  void PutTo(COutputStream& out) const;
  inline uint GetValue() const { return mValue; }
  inline void Add(uint value) { mValue |= value; }

private:
  uint mValue;
};

// What a surface or an object is made of, for the engine's collision.
class CCollisionMaterial {
public:
  CCollisionMaterial(NCollisionMaterial::ECollisionOrientation orientation,
                     NCollisionMaterial::EMaterialType material,
                     NCollisionMaterial::EWorldType world, uint behaviors, uint filters);
  CCollisionMaterial(CInputStream& in);

  static CCollisionMaterial DefaultCollisionMaterial();
  static CCollisionMaterial EmptyCollisionMaterial();
  static CCollisionMaterial FullCollisionMaterial();
  static CCollisionMaterial BuildFromLists(const CCollisionBehaviorList& behaviors,
                                           const CCollisionFilterList& filters);
  static CCollisionMaterial MergeSurfaceWithObjectMaterial(CCollisionMaterial surface,
                                                           CCollisionMaterial object);

  void PutTo(COutputStream& out) const;
  void UnionWith(const CCollisionMaterial& other);
  void IntersectWith(const CCollisionMaterial& other);
  NCollisionMaterial::EMaterialType GetMaterialType() const;
  NCollisionMaterial::EWorldType GetWorldType() const;
  CCollisionBehaviorList GetBehaviorList() const;
  CCollisionFilterList GetFilterList() const;

  inline NCollisionMaterial::ECollisionOrientation GetOrientation() const { return mOrientation; }
  inline uint GetBehaviors() const { return mBehaviors; }
  inline uint GetFilters() const { return mFilters; }
  inline void AddBehaviors(uint behaviors) { mBehaviors |= behaviors; }
  inline void RemoveBehaviors(uint behaviors) { mBehaviors &= ~behaviors; }
  inline void AddFilters(uint filters) { mFilters |= filters; }
  inline void RemoveFilters(uint filters) { mFilters &= ~filters; }
  inline void SetFilters(uint filters) { mFilters = filters; }
  inline void SetOrientation(NCollisionMaterial::ECollisionOrientation orientation) { mOrientation = orientation; }
  inline void SetMaterialType(NCollisionMaterial::EMaterialType material) { mMaterial = material; }
  inline void SetWorldType(NCollisionMaterial::EWorldType world) { mWorld = world; }
  // Inline in the game, too.
  inline bool operator==(const CCollisionMaterial& other) const {
    return mOrientation == other.mOrientation && mMaterial == other.mMaterial && mWorld == other.mWorld &&
           mBehaviors == other.mBehaviors && mFilters == other.mFilters;
  }
  inline bool operator!=(const CCollisionMaterial& other) const { return !(*this == other); }

private:
  NCollisionMaterial::ECollisionOrientation mOrientation;
  NCollisionMaterial::EMaterialType mMaterial;
  NCollisionMaterial::EWorldType mWorld;
  uint mBehaviors;
  uint mFilters;
};
CHECK_SIZEOF(CCollisionMaterial, 0x14);
