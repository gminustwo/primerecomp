#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"

namespace NGamePhysicsUtilsMP1 {
// The new materials' numbers; most of them have no name yet.
static inline NCollisionMaterial::EMaterialType Type(int type) { return NCollisionMaterial::EMaterialType(type); }

CCollisionMaterial TranslateMP1Material(const CMaterialListMP1& list) {
  CCollisionMaterial result = TranslatePositiveMP1Material(list);
  if (list.HasMaterial(kMT_Solid)) {
    // What isn't let through is met.
    CCollisionMaterial negative = TranslateNegativeMP1Material(list);
    negative.SetFilters(~negative.GetFilters() & 0x36000);
    result.UnionWith(negative);
  }
  return result;
}

CCollisionMaterial TranslatePositiveMP1Material(const CMaterialListMP1& list) {
  CCollisionMaterial result = CCollisionMaterial::EmptyCollisionMaterial();
  if (list.HasMaterial(kMT_Solid)) {
    result.AddFilters(NCollisionMaterial::kCF_Player);
  }
  if (list.HasMaterial(kMT_AIBlock)) {
    result.AddFilters(NCollisionMaterial::kCF_AI);
  }
  if (list.HasMaterial(kMT_NonSolidDamageable)) {
    result.AddFilters(NCollisionMaterial::kCF_Projectile);
  }
  if (list.HasMaterial(kMT_Player)) {
    result.AddFilters(0x4);
  }
  if (list.HasMaterial(kMT_Character)) {
    result.AddFilters(0x1);
  }
  if (list.HasMaterial(kMT_Projectile)) {
    result.AddFilters(0x8);
  }
  if (list.HasMaterial(kMT_Platform)) {
    result.AddFilters(0x2);
  }
  if (list.HasMaterial(kMT_CollisionActor)) {
    result.AddFilters(0x40);
  }
  if (list.HasMaterial(kMT_Occluder)) {
    result.AddFilters(0x80000);
  }
  if (list.HasMaterial(kMT_SeeThrough)) {
    result.AddFilters(0x1000);
  }
  if (list.HasMaterial(kMT_Debris)) {
    result.AddFilters(0x100000);
  }
  if (list.HasMaterial(kMT_NoStaticCollision)) {
    result.AddFilters(0x410);
  }
  if (list.HasMaterial(kMT_Orbit)) {
    result.AddFilters(0x800);
  }
  if (list.HasMaterial(kMT_GroundCollider)) {
    result.AddFilters(0x100);
  }
  if (list.HasMaterial(kMT_HalfPipe)) {
    result.AddBehaviors(0x4);
  }
  if (list.HasMaterial(kMT_Immovable)) {
    result.AddBehaviors(0x8);
  }
  if (list.HasMaterial(kMT_NoPlayerCollision)) {
    result.AddBehaviors(0x110);
  }
  if (list.HasMaterial(kMT_Pillar)) {
    result.AddBehaviors(0x200);
  }
  if (list.HasMaterial(kMT_Ceiling)) {
    result.SetOrientation(NCollisionMaterial::kCO_Ceiling);
  }
  if (list.HasMaterial(kMT_Wall)) {
    result.SetOrientation(NCollisionMaterial::kCO_Wall);
  }
  if (list.HasMaterial(kMT_Floor)) {
    result.SetOrientation(NCollisionMaterial::kCO_Floor);
  }
  if (list.HasMaterial(kMT_NoStepLogic)) {
    result.SetMaterialType(Type(0));
  } else if (list.HasMaterial(kMT_Stone)) {
    result.SetMaterialType(Type(27));
  } else if (list.HasMaterial(kMT_Metal)) {
    result.SetMaterialType(Type(12));
  } else if (list.HasMaterial(kMT_Grass)) {
    result.SetMaterialType(Type(7));
  } else if (list.HasMaterial(kMT_Ice)) {
    result.SetMaterialType(NCollisionMaterial::kMT_Ice);
  } else if (list.HasMaterial(kMT_MetalGrating)) {
    result.SetMaterialType(Type(13));
  } else if (list.HasMaterial(kMT_Phazon)) {
    result.SetMaterialType(NCollisionMaterial::kMT_Phazon);
  } else if (list.HasMaterial(kMT_Dirt)) {
    result.SetMaterialType(Type(3));
  } else if (list.HasMaterial(kMT_Lava)) {
    result.SetMaterialType(Type(9));
  } else if (list.HasMaterial(kMT_LavaStone)) {
    result.SetMaterialType(Type(10));
  } else if (list.HasMaterial(kMT_Snow)) {
    result.SetMaterialType(Type(25));
  } else if (list.HasMaterial(kMT_MudSlow)) {
    result.SetMaterialType(NCollisionMaterial::kMT_MudSlow);
  } else if (list.HasMaterial(kMT_Mud)) {
    result.SetMaterialType(Type(11));
  } else if (list.HasMaterial(kMT_Glass)) {
    result.SetMaterialType(Type(18));
  } else if (list.HasMaterial(kMT_Shield)) {
    result.SetMaterialType(Type(24));
  } else if (list.HasMaterial(kMT_Sand)) {
    result.SetMaterialType(Type(22));
  } else if (list.HasMaterial(kMT_Wood)) {
    result.SetMaterialType(Type(28));
  } else if (list.HasMaterial(kMT_Organic)) {
    result.SetMaterialType(Type(16));
  }
  return result;
}

CCollisionMaterial TranslateNegativeMP1Material(const CMaterialListMP1& list) {
  CCollisionMaterial result = CCollisionMaterial::EmptyCollisionMaterial();
  if (list.HasMaterial(kMT_AIPassthrough)) {
    result.AddFilters(NCollisionMaterial::kCF_AI);
  }
  if (list.HasMaterial(kMT_CameraPassthrough)) {
    result.AddFilters(NCollisionMaterial::kCF_Unknown4000);
  }
  if (list.HasMaterial(kMT_ProjectilePassthrough)) {
    result.AddFilters(NCollisionMaterial::kCF_Projectile);
  }
  if (list.HasMaterial(kMT_ScanPassthrough)) {
    result.AddFilters(0x20000);
  }
  return result;
}

CMaterialListMP1 TranslateCollisionMaterial(const CCollisionMaterial& material) {
  const uint filters = material.GetFilters();
  const uint behaviors = material.GetBehaviors();
  CMaterialListMP1 result;
  if ((filters & NCollisionMaterial::kCF_Player) != 0) {
    result.Add(kMT_Solid);
    if ((filters & NCollisionMaterial::kCF_AI) == 0) {
      result.Add(kMT_AIPassthrough);
    }
    if ((filters & NCollisionMaterial::kCF_Unknown4000) == 0) {
      result.Add(kMT_CameraPassthrough);
    }
    if ((filters & NCollisionMaterial::kCF_Projectile) == 0) {
      result.Add(kMT_ProjectilePassthrough);
    }
    if ((filters & 0x20000) == 0) {
      result.Add(kMT_ScanPassthrough);
    }
  }
  if ((filters & NCollisionMaterial::kCF_AI) != 0) {
    result.Add(kMT_AIBlock);
  }
  if ((filters & NCollisionMaterial::kCF_Projectile) != 0) {
    result.Add(kMT_NonSolidDamageable);
  }
  if ((filters & 0x4) != 0) {
    result.Add(kMT_Player);
  }
  if ((filters & 0x1) != 0) {
    result.Add(kMT_Character);
  }
  if ((filters & 0x8) != 0) {
    result.Add(kMT_Projectile);
  }
  if ((filters & 0x2) != 0) {
    result.Add(kMT_Platform);
  }
  if ((filters & 0x40) != 0) {
    result.Add(kMT_CollisionActor);
  }
  if ((filters & 0x80000) != 0) {
    result.Add(kMT_Occluder);
  }
  if ((filters & 0x1000) != 0) {
    result.Add(kMT_SeeThrough);
  }
  if ((filters & 0x100000) != 0) {
    result.Add(kMT_Debris);
  }
  if ((filters & 0x410) != 0) {
    result.Add(kMT_NoStaticCollision);
  }
  if ((filters & 0x800) != 0) {
    result.Add(kMT_Orbit);
  }
  if ((filters & 0x100) != 0) {
    result.Add(kMT_GroundCollider);
  }
  if ((behaviors & 0x4) != 0) {
    result.Add(kMT_HalfPipe);
  }
  if ((behaviors & 0x8) != 0) {
    result.Add(kMT_Immovable);
  }
  if ((behaviors & 0x110) != 0) {
    result.Add(kMT_NoPlayerCollision);
  }
  if ((behaviors & 0x200) != 0) {
    result.Add(kMT_Pillar);
  }
  switch (material.GetOrientation()) {
  case NCollisionMaterial::kCO_Ceiling:
    result.Add(kMT_Pillar); // sic, not kMT_Ceiling
    break;
  case NCollisionMaterial::kCO_Wall:
    result.Add(kMT_Wall);
    break;
  case NCollisionMaterial::kCO_Floor:
    result.Add(kMT_Floor);
    break;
  default:
    break;
  }
  switch (int(material.GetMaterialType())) {
  case 0:
    result.Add(kMT_NoStepLogic);
    break;
  case 3:
    result.Add(kMT_Dirt);
    break;
  case 7:
    result.Add(kMT_Grass);
    break;
  case 8:
    result.Add(kMT_Ice);
    break;
  case 9:
    result.Add(kMT_Lava);
    break;
  case 10:
    result.Add(kMT_LavaStone);
    break;
  case 11:
    result.Add(kMT_Mud);
    break;
  case 12:
    result.Add(kMT_Metal);
    break;
  case 13:
    result.Add(kMT_MetalGrating);
    break;
  case 15:
    result.Add(kMT_MudSlow);
    break;
  case 16:
    result.Add(kMT_Organic);
    break;
  case 17:
    result.Add(kMT_Phazon);
    break;
  case 18:
    result.Add(kMT_Glass);
    break;
  case 22:
    result.Add(kMT_Sand);
    break;
  case 24:
    result.Add(kMT_Shield);
    break;
  case 25:
    result.Add(kMT_Snow);
    break;
  case 27:
    result.Add(kMT_Stone);
    break;
  case 28:
    result.Add(kMT_Wood);
    break;
  }
  return result;
}

uint TranslateMP1OrientationFlags(const CMaterialListMP1& list) {
  uint result = 0;
  if (list.HasMaterial(kMT_Floor)) {
    result |= 1;
  }
  if (list.HasMaterial(kMT_Wall)) {
    result |= 2;
  }
  if (list.HasMaterial(kMT_Ceiling)) {
    result |= 4;
  }
  return result;
}

CCollisionInfoMP1 TranslateCollisionContacts(const CCollisionContact& own, const CCollisionContact& other,
                                             const CCollisionInfoList& list) {
  const CMaterialListMP1 left = TranslateCollisionMaterial(own.GetMaterial());
  const CMaterialListMP1 right = TranslateCollisionMaterial(other.GetMaterial());
  return CCollisionInfoMP1(other.GetCollisionPoint(list), left, right, other.GetNormal(), own.GetNormal());
}

CCollisionInfoMP1 TranslateCollisionImpact(TPhysicsObjectId own, const CCollisionImpact& impact,
                                           const CCollisionInfoList& list) {
  return TranslateCollisionContacts(impact.GetContact(own), impact.GetOtherContact(own), list);
}

CCollisionInfoListMP1 TranslateCollisionInfoList(TPhysicsObjectId own, const CCollisionInfoList& list) {
  CCollisionInfoListMP1 result;
  for (const CCollisionInfo& info : list.GetInfos()) {
    for (int i = 0; i < info.GetImpactCount(); ++i) {
      result.Add(TranslateCollisionImpact(own, info.GetImpact(list, i), list));
      if (result.IsFull()) {
        return result;
      }
    }
  }
  return result;
}
} // namespace NGamePhysicsUtilsMP1
