#include "MetroidPrime/Typedefs/ScriptedMotionTimestamp/IScriptedMotionTimestamp.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/NScriptedMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_Absolute.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_Normalized.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_PickRandomPercent.hpp"

IScriptedMotionTimestamp::IScriptedMotionTimestamp(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IScriptedMotionTimestamp::~IScriptedMotionTimestamp() {}

TYPEDEF_INTERFACE_SOURCE(ScriptedMotionTimestamp)

float IScriptedMotionTimestamp::EvaluateTimestamp(NScriptedMotion::IContext& context, float duration,
                                                  const SLdrIScriptedMotionTimestamp& timestamp) {
  switch (uint(timestamp.GetTypedefInterfaceType())) {
  case 0x53ca6e7d: // CScriptedMotionTimestamp_Absolute
    return CMath::FastMin(duration, static_cast< const SLdrScriptedMotionTimestamp_Absolute& >(timestamp).mTime);
  case 0x3cca7bb9: // CScriptedMotionTimestamp_Normalized
    return static_cast< const SLdrScriptedMotionTimestamp_Normalized& >(timestamp).mFraction * duration;
  case 0xc826eb23: { // CScriptedMotionTimestamp_PickRandomPercent
    const SLdrScriptedMotionTimestamp_PickRandomPercent& data =
        static_cast< const SLdrScriptedMotionTimestamp_PickRandomPercent& >(timestamp);
    return context.GetRandom().RangeF(data.mMinFraction, data.mMaxFraction) * duration;
  }
  default:
    return 0.f;
  }
}
