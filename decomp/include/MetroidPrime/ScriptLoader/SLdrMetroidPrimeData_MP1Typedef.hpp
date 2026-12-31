#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIceAttack_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIcePQAttack_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIceVulnerability_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIdleCameraShakeData_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialVariableInfoMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPoisonMissileCloud_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectedShadowDataMP1.hpp"

struct SLdrMetroidPrimeData_MP1Typedef final {
  CObjectId x0_;
  CObjectId x10_;
  CObjectId x20_;
  CObjectId x30_;
  CObjectId x40_;
  CObjectId x50_;
  CObjectId x60_;
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrIdleCameraShakeData_MP1Typedef x368_;
  SLdrIdleCameraShakeData_MP1Typedef x408_;
  SLdrIdleCameraShakeData_MP1Typedef x4a8_;
  SLdrIceAttack_MP1Typedef mIceAttack;
  SLdrIcePQAttack_MP1Typedef x5fc_;
  SLdrIcePQAttack_MP1Typedef x780_;
  SLdrIcePQAttack_MP1Typedef x904_;
  SLdrIcePQAttack_MP1Typedef xa88_;
  CObjectId xc0c_;
  SLdrContactDamage_MP1Typedef xc1c_;
  SLdrIdleCameraShakeData_MP1Typedef xc44_;
  SLdrContactDamage_MP1Typedef xce4_;
  SLdrIdleCameraShakeData_MP1Typedef xd0c_;
  SLdrPoisonMissileCloud_MP1Typedef mPoisonMissileCloud;
  SLdrContactDamage_MP1Typedef xe48_;
  SLdrIdleCameraShakeData_MP1Typedef xe70_;
  SLdrIceVulnerability_MP1Typedef xf10_;
  SLdrIceVulnerability_MP1Typedef xfa0_;
  SLdrIceVulnerability_MP1Typedef x1030_;
  SLdrIceVulnerability_MP1Typedef x10c0_;
  SLdrProjectedShadowDataMP1 mProjectedShadowDataMP1;
  SLdrMaterialVariableInfoMP1 mMaterialVariableInfoMP1;
  int x1188_;
  float x118c_;
  bool x1190_;

  SLdrMetroidPrimeData_MP1Typedef();
  SLdrMetroidPrimeData_MP1Typedef(SLdrMetroidPrimeData_MP1Typedef&& other) = default;
  ~SLdrMetroidPrimeData_MP1Typedef();
  SLdrMetroidPrimeData_MP1Typedef& operator=(SLdrMetroidPrimeData_MP1Typedef&& other) = default;

  static void Load(SLdrMetroidPrimeData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMetroidPrimeData_MP1Typedef& from, SLdrMetroidPrimeData_MP1Typedef& to);
  static SLdrMetroidPrimeData_MP1Typedef MakeCopy(const SLdrMetroidPrimeData_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrMetroidPrimeData_MP1Typedef, 0x1198);
