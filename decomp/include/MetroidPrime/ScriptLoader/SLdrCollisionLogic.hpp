#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrClippingAvoidanceJoint.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviors.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialType.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRuleSetData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWorldType.hpp"

struct SLdrCollisionLogic final : SGOComponentProperties {
  SLdrRuleSetData mRuleSetData;
  SLdrCollisionFilters x30_;
  SLdrCollisionFilters x46_;
  SLdrCollisionFilters x5c_;
  SLdrCollisionBehaviors x72_;
  SLdrCollisionBehaviors x80_;
  rstl::string x90_;
  SLdrMaterialType mMaterialType;
  SLdrWorldType mWorldType;
  TSLdrVector< SLdrClippingAvoidanceJoint > xb0_;
  rstl::rc_ptr< STypedefInterfaceProperties > xd8_;
  float xe8_;
  float xec_;
  float xf0_;
  float xf4_;
  float xf8_;
  bool xfc_;
  bool xfd_;
  bool xfe_;
  bool xff_;
  bool x100_;
  bool x101_;

  SLdrCollisionLogic();
  SLdrCollisionLogic(SLdrCollisionLogic&& other) = default;
  ~SLdrCollisionLogic() override;
  SLdrCollisionLogic& operator=(SLdrCollisionLogic&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCollisionLogic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionLogic& from, SLdrCollisionLogic& to);
  static SLdrCollisionLogic MakeCopy(const SLdrCollisionLogic& from);
};
CHECK_SIZEOF(SLdrCollisionLogic, 0x108);
