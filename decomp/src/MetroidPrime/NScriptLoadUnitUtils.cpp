#include "MetroidPrime/NScriptLoadUnitUtils.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CEnvironmentVariableManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CUniverseStateManager.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

// The names here are guesses.
namespace {
enum ETokenType { kTT_Variable, kTT_Operator, kTT_Number };

enum EOperator { kO_Equal, kO_NotEqual, kO_Less, kO_Greater, kO_LessOrEqual, kO_GreaterOrEqual, kO_And, kO_Or };

// An operator that waits for its two values.
struct SOperation {
  explicit SOperation(EOperator op) : mOperator(op) {}

  rstl::optional_object< EOperator > mOperator;
  rstl::reserved_vector< int, 2 > mValues;
};
CHECK_SIZEOF(SOperation, 0x14);
}

static inline int Evaluate(const SOperation& operation) {
  const int a = operation.mValues[0];
  const int b = operation.mValues[1];
  switch (*operation.mOperator) {
  case kO_Equal:
    return a == b;
  case kO_NotEqual:
    return a != b;
  case kO_Less:
    return a < b;
  case kO_Greater:
    return a > b;
  case kO_LessOrEqual:
    return a <= b;
  case kO_GreaterOrEqual:
    return a >= b;
  case kO_And:
    return a != 0 && b != 0;
  case kO_Or:
    return a != 0 || b != 0;
  }
  return 0;
}

// The area's own variable, or that of the closest loaded area around it that has one; 0 without any.
static inline int GetVariable(const CGuid& id, const CUniverseStateManager& universe, const CGameAreaManager& areas,
                              const CObjectId& area, const CObjectId& parent) {
  if (const CAreaState* const state = universe.GetAreaState(area)) {
    const rstl::optional_object< int > value = state->GetEnvironmentVars().GetValue(id);
    if (value.valid()) {
      return *value;
    }
  }
  for (const CGameArea* around = areas.GetLoadedAreaByAssetId(parent).get(); around != nullptr;
       around = areas.GetLoadedAreaByAssetId(around->GetParentAssetId()).get()) {
    if (const CAreaState* const state = universe.GetAreaState(around->GetAssetId())) {
      const rstl::optional_object< int > value = state->GetEnvironmentVars().GetValue(id);
      if (value.valid()) {
        return *value;
      }
    }
  }
  return 0;
}

// The condition is written operator first, then its two values, each of which may be an operator again.
bool NScriptLoadUnitUtils::EvaluateLoadUnitLogic(CInputStream& in, CUniverseStateManager& universe,
                                                 const CGameAreaManager& areas, const CObjectId& area,
                                                 const CObjectId& parent) {
  const ushort count = in.ReadUint16();
  if (count == 0) {
    return true;
  }

  rstl::vector< SOperation > open;
  open.reserve(10);
  for (int i = 0; i < count; ++i) {
    switch (in.ReadUint16()) {
    case kTT_Variable: {
      const CGuid id(in);
      const rstl::string name(in);
      open.back().mValues.push_back(GetVariable(id, universe, areas, area, parent));
      break;
    }
    case kTT_Operator: {
      const SOperation operation(EOperator(in.ReadUint16()));
      rstl::reserve_by_doubling(open, ulong(long(open.size())) + 1, 1);
      open.push_back(operation);
      break;
    }
    case kTT_Number:
      open.back().mValues.push_back(in.ReadInt32());
      break;
    }

    while (open.back().mOperator.valid() && open.back().mValues.size() == 2) {
      const int result = Evaluate(open.back());
      open.pop_back();
      if (open.empty()) {
        return result != 0;
      }
      open.back().mValues.push_back(result);
    }
  }
  return true;
}
