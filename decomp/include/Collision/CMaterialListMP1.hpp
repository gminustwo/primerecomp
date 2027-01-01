#pragma once

#include "types.h"

// Bits of a CMaterialListMP1. Names and values from the GameCube game: not checked
// against Remastered's code.
enum EMaterialTypesMP1 {
  kMT_NoStepLogic = 0,
  kMT_Stone = 1,
  kMT_Metal = 2,
  kMT_Grass = 3,
  kMT_Ice = 4,
  kMT_Pillar = 5,
  kMT_MetalGrating = 6,
  kMT_Phazon = 7,
  kMT_Dirt = 8,
  kMT_Lava = 9,
  kMT_LavaStone = 10,
  kMT_Snow = 11,
  kMT_MudSlow = 12,
  kMT_HalfPipe = 13,
  kMT_Mud = 14,
  kMT_Glass = 15,
  kMT_Shield = 16,
  kMT_Sand = 17,
  kMT_ProjectilePassthrough = 18,
  kMT_Solid = 19,
  kMT_NoPlatformCollision = 20,
  kMT_CameraPassthrough = 21,
  kMT_Wood = 22,
  kMT_Organic = 23,
  kMT_NoEdgeCollision = 24,
  kMT_RedundantEdgeOrFlippedTri = 25,
  kMT_SeeThrough = 26,
  kMT_ScanPassthrough = 27,
  kMT_AIPassthrough = 28,
  kMT_Ceiling = 29,
  kMT_Wall = 30,
  kMT_Floor = 31,
  kMT_Player = 32,
  kMT_Character = 33,
  kMT_Trigger = 34,
  kMT_Projectile = 35,
  kMT_Bomb = 36,
  kMT_GroundCollider = 37,
  kMT_NoStaticCollision = 38,
  kMT_Scannable = 39,
  kMT_Target = 40,
  kMT_Orbit = 41,
  kMT_Occluder = 42,
  kMT_Immovable = 43,
  kMT_Debris = 44,
  kMT_PowerBomb = 45,
  kMT_Unknown46 = 46,
  kMT_CollisionActor = 47,
  kMT_AIBlock = 48,
  kMT_Platform = 49,
  kMT_NonSolidDamageable = 50,
  kMT_RadarObject = 51,
  kMT_PlatformSlave = 52,
  kMT_AIJoint = 53,
  kMT_Unknown54 = 54,
  kMT_SolidCharacter = 55,
  kMT_ExcludeFromLineOfSightTest = 56,
  kMT_ExcludeFromRadar = 57,
  kMT_NoPlayerCollision = 58,
  kMT_SixtyThree = 63
};

class CMaterialListMP1 {
public:
  inline CMaterialListMP1() : mValue(0) {}
  inline explicit CMaterialListMP1(ulong value) : mValue(value) {}
  inline explicit CMaterialListMP1(EMaterialTypesMP1 m1) : mValue(Bit(m1)) {}
  inline CMaterialListMP1(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2) : mValue(Bit(m1) | Bit(m2)) {}
  inline CMaterialListMP1(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3)
  : mValue(Bit(m1) | Bit(m2) | Bit(m3)) {}
  inline CMaterialListMP1(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3,
                          EMaterialTypesMP1 m4)
  : mValue(Bit(m1) | Bit(m2) | Bit(m3) | Bit(m4)) {}
  inline CMaterialListMP1(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3,
                          EMaterialTypesMP1 m4, EMaterialTypesMP1 m5)
  : mValue(Bit(m1) | Bit(m2) | Bit(m3) | Bit(m4) | Bit(m5)) {}

  inline void Add(EMaterialTypesMP1 material) { mValue |= Bit(material); }
  inline void Add(const CMaterialListMP1& other) { mValue |= other.mValue; }
  inline void Remove(EMaterialTypesMP1 material) { mValue &= ~Bit(material); }
  inline void Remove(const CMaterialListMP1& other) { mValue &= ~other.mValue; }
  inline bool HasMaterial(EMaterialTypesMP1 material) const { return (mValue & Bit(material)) != 0; }
  inline bool SharesMaterials(const CMaterialListMP1& other) const {
    return (other.mValue & mValue) != 0;
  }
  inline CMaterialListMP1 Union(const CMaterialListMP1& other) const {
    return CMaterialListMP1(mValue | other.mValue);
  }
  inline ulong GetValue() const { return mValue; }

  // The lowest bit set among the first 32, or -1.
  static int BitPosition(ulong flags);

private:
  static inline ulong Bit(EMaterialTypesMP1 material) { return 1ul << material; }

  ulong mValue;
};
CHECK_SIZEOF(CMaterialListMP1, 8);
