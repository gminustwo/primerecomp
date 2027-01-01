#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAddVarBuilder;
class CBuildContext;
class CColor4f16;
class CInputStream;
class CQuaternion;
class CVector3f;

enum EParticleVariableType { // the names are guesses
  kPVT_Real32 = 0,
  kPVT_Int32 = 1,
  kPVT_Color = 2,
  kPVT_Vector3 = 3,
  kPVT_Rotation = 4
};

// The number of a variable of an effect.
struct SParticleVarHandle {
  inline explicit SParticleVarHandle(int idx = -1)
  : mIdx(short(idx)) {}

  inline bool IsValid() const { return mIdx != -1; }

  short mIdx;
};
struct SParticleVarRealHandle : SParticleVarHandle {
  using SParticleVarHandle::SParticleVarHandle;
};
struct SParticleVarIntHandle : SParticleVarHandle {
  using SParticleVarHandle::SParticleVarHandle;
};
struct SParticleVarColorHandle : SParticleVarHandle {
  using SParticleVarHandle::SParticleVarHandle;
};
struct SParticleVarVector3Handle : SParticleVarHandle {
  using SParticleVarHandle::SParticleVarHandle;
};
struct SParticleVarRotationHandle : SParticleVarHandle {
  using SParticleVarHandle::SParticleVarHandle;
};

// The variables of an effect that the game can set by their name.
class CParticleVariablesDescription {
public:
  CParticleVariablesDescription(CBuildContext& ctx, CInputStream& in);
  ~CParticleVariablesDescription();

  const NEvaluator::SAddVarAddress* GetVarAddressFromHandle(const SParticleVarHandle& handle) const;
  const float* GetRealMemoryFromHandle(const SParticleVarHandle& handle) const;
  const float* GetDefaultReal32(const SParticleVarRealHandle& handle) const;
  const int* GetDefaultInt32(const SParticleVarIntHandle& handle) const;
  const CColor4f16* GetDefaultColor(const SParticleVarColorHandle& handle) const;
  const CVector3f* GetDefaultVector3(const SParticleVarVector3Handle& handle) const;
  const CQuaternion* GetDefaultRotation(const SParticleVarRotationHandle& handle) const;
  short GetVarHandleDataByType(const CGuid& guid, EParticleVariableType type) const;
  short GetOnlyVarHandleDataByType(EParticleVariableType type) const;
  int GetOnlyVarHandleDataByTypeAndOffset(EParticleVariableType type, int first) const;
  SParticleVarRealHandle GetReal32Handle(const CGuid& guid) const;
  SParticleVarIntHandle GetInt32Handle(const CGuid& guid) const;
  SParticleVarColorHandle GetColorHandle(const CGuid& guid) const;
  SParticleVarVector3Handle GetVector3Handle(const CGuid& guid) const;
  SParticleVarRotationHandle GetRotationHandle(const CGuid& guid) const;
  SParticleVarHandle GetVarHandleByType(const CGuid& guid, EParticleVariableType type) const;
  EParticleVariableType GetVariableType(const CGuid& guid) const;
  static short CreateInvalidHandleInternal(); // the result's type is a guess
  SParticleVarRealHandle GetOnlyReal32Handle() const;
  SParticleVarIntHandle GetOnlyInt32Handle() const;
  SParticleVarColorHandle GetOnlyColorHandle() const;
  SParticleVarVector3Handle GetOnlyVector3Handle() const;
  SParticleVarRotationHandle GetOnlyRotationHandle() const;
  static bool IsHandleValidInternal(short handle);

  void FinalizeRef(CBuildContext& ctx);
  void InitializeDefaultValues(rstl::memory_array< float >& vars) const;

private:
  struct SVar { // guess
    uint mType : 3;
    uint mSize : 3;     // in floats
    uint mDefault : 26; // in floats
    NEvaluator::SAddVarAddress mAddress;
  };
  struct SReadState { // guess
    CAddVarBuilder* mVars;
    int mDefault;
  };

  // The game has no name for it.
  void ReadVar(CInputStream& in, SReadState& state, EParticleVariableType type,
               NEvaluator::EValueType valueType, int id, uint size);
  inline const float* GetDefault(const SVar& var) const { return mDefaults.get() + var.mDefault; }

  rstl::vector< CGuid > mGuids;
  rstl::vector< SVar > mVars;
  rstl::single_ptr< float > mDefaults;
  uint mDefaultCount;
};
CHECK_SIZEOF(CParticleVariablesDescription, 0x30);

// The variables of a running effect.
class CParticleVariables {
public:
  CParticleVariables();

  void Init(const CParticleVariablesDescription* description, rstl::memory_array< float >& vars);

  const float* GetReal32(const SParticleVarRealHandle& handle) const;
  const int* GetInt32(const SParticleVarIntHandle& handle) const;
  const CColor4f16* GetColor(const SParticleVarColorHandle& handle) const;
  const CVector3f* GetVector3(const SParticleVarVector3Handle& handle) const;
  const CQuaternion* GetRotation(const SParticleVarRotationHandle& handle) const;

  // The results are guesses: whether there is such a variable.
  void BindReal32(const SParticleVarRealHandle& handle, float value);
  void BindInt32(const SParticleVarIntHandle& handle, int value);
  void BindColor(const SParticleVarColorHandle& handle, const CColor4f16& value);
  void BindVector3(const SParticleVarVector3Handle& handle, const CVector3f& value);
  void BindRotation(const SParticleVarRotationHandle& handle, const CQuaternion& value);

  inline const CParticleVariablesDescription* GetDescription() const {
    return mDescription;
  } // guess

private:
  inline void* GetVar(const SParticleVarHandle& handle) const; // guess

  const CParticleVariablesDescription* mDescription;
  rstl::memory_array< float > mVars;
};
CHECK_SIZEOF(CParticleVariables, 0x18);
