#include "Kyoto/Particles/CParticleVariables.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CAddVarBuilder.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

void CParticleVariablesDescription::ReadVar(CInputStream& in, SReadState& state,
                                            EParticleVariableType type,
                                            NEvaluator::EValueType valueType, int id, uint size) {
  const CGuid guid(in);
  SVar var;
  var.mType = type;
  var.mSize = size / sizeof(float);
  var.mDefault = state.mDefault;
  var.mAddress = state.mVars->AddDefinedVar(NEvaluator::kVC_System, valueType, id, nullptr);
  mGuids.push_back(guid);
  mVars.push_back(var);
  state.mDefault += size / sizeof(float);
}

CParticleVariablesDescription::CParticleVariablesDescription(CBuildContext& ctx, CInputStream& in)
: mDefaultCount(0) {
  const uint count = in.ReadUint16();
  const uint realCount = in.ReadUint16();
  const uint intCount = in.ReadUint16();
  const uint colorCount = in.ReadUint16();
  const uint vectorCount = in.ReadUint16();
  const uint rotationCount = in.ReadUint16();
  const uint defaultsSize = in.ReadUint16();
  mGuids.reserve(count);
  mVars.reserve(count);

  SReadState state = {ctx.VarBuilder(NEvaluator::kVC_System, 0xffff), 0};
  for (uint i = 0; i < realCount; ++i) {
    ReadVar(in, state, kPVT_Real32, NEvaluator::kVT_Real, state.mVars->NewRealId(), sizeof(float));
  }
  for (uint i = 0; i < intCount; ++i) {
    ReadVar(in, state, kPVT_Int32, NEvaluator::kVT_Int, state.mVars->NewIntId(), sizeof(int));
  }
  for (uint i = 0; i < colorCount; ++i) {
    // The game does take the number of an integer here.
    ReadVar(in, state, kPVT_Color, NEvaluator::kVT_Color, state.mVars->NewIntId(),
            sizeof(CColor4f16));
  }
  for (uint i = 0; i < vectorCount; ++i) {
    ReadVar(in, state, kPVT_Vector3, NEvaluator::kVT_Vector, state.mVars->NewVectorId(),
            sizeof(CVector3f));
  }
  for (uint i = 0; i < rotationCount; ++i) {
    ReadVar(in, state, kPVT_Rotation, NEvaluator::kVT_Rotation, state.mVars->NewRotationId(),
            sizeof(CQuaternion));
  }

  if (defaultsSize == 0) {
    return;
  }
  void* const defaults =
      CMemory::Alloc(defaultsSize, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8");
  float* next = static_cast< float* >(defaults);
  for (uint i = 0; i < realCount; ++i) {
    *next++ = in.ReadReal32();
  }
  for (uint i = 0; i < intCount; ++i) {
    *reinterpret_cast< int* >(next++) = in.ReadInt32();
  }
  for (uint i = 0; i < colorCount; ++i) {
    new (next) CColor4f16(in);
    next += sizeof(CColor4f16) / sizeof(float);
  }
  for (uint i = 0; i < vectorCount; ++i) {
    new (next) CVector3f(in);
    next += sizeof(CVector3f) / sizeof(float);
  }
  for (uint i = 0; i < rotationCount; ++i) {
    new (next) CQuaternion(in);
    next += sizeof(CQuaternion) / sizeof(float);
  }
  mDefaults.reset(static_cast< float* >(defaults));
  mDefaultCount = defaultsSize / sizeof(float);
}

CParticleVariablesDescription::~CParticleVariablesDescription() {}

short CParticleVariablesDescription::CreateInvalidHandleInternal() { return -1; }

bool CParticleVariablesDescription::IsHandleValidInternal(short handle) { return handle != -1; }

const float*
CParticleVariablesDescription::GetRealMemoryFromHandle(const SParticleVarHandle& handle) const {
  if (!handle.IsValid() || mDefaults.get() == nullptr) {
    return nullptr;
  }
  return GetDefault(mVars[handle.mIdx]);
}

short CParticleVariablesDescription::GetVarHandleDataByType(const CGuid& guid,
                                                            EParticleVariableType type) const {
  for (int i = 0; i < mGuids.size(); ++i) {
    if (mVars[i].mType == uint(type) && mGuids[i] == guid) {
      return i;
    }
  }
  return -1;
}

short CParticleVariablesDescription::GetOnlyVarHandleDataByType(EParticleVariableType type) const {
  const int idx = GetOnlyVarHandleDataByTypeAndOffset(type, 0);
  if (idx == -1 || GetOnlyVarHandleDataByTypeAndOffset(type, idx + 1) != -1) {
    return -1;
  }
  return idx;
}

int CParticleVariablesDescription::GetOnlyVarHandleDataByTypeAndOffset(EParticleVariableType type,
                                                                       int first) const {
  for (int i = first; i < mGuids.size(); ++i) {
    if (mVars[i].mType == uint(type)) {
      return i;
    }
  }
  return -1;
}

SParticleVarRealHandle CParticleVariablesDescription::GetReal32Handle(const CGuid& guid) const {
  return SParticleVarRealHandle(GetVarHandleDataByType(guid, kPVT_Real32));
}

SParticleVarIntHandle CParticleVariablesDescription::GetInt32Handle(const CGuid& guid) const {
  return SParticleVarIntHandle(GetVarHandleDataByType(guid, kPVT_Int32));
}

SParticleVarColorHandle CParticleVariablesDescription::GetColorHandle(const CGuid& guid) const {
  return SParticleVarColorHandle(GetVarHandleDataByType(guid, kPVT_Color));
}

SParticleVarVector3Handle CParticleVariablesDescription::GetVector3Handle(const CGuid& guid) const {
  return SParticleVarVector3Handle(GetVarHandleDataByType(guid, kPVT_Vector3));
}

SParticleVarRotationHandle
CParticleVariablesDescription::GetRotationHandle(const CGuid& guid) const {
  return SParticleVarRotationHandle(GetVarHandleDataByType(guid, kPVT_Rotation));
}

SParticleVarHandle
CParticleVariablesDescription::GetVarHandleByType(const CGuid& guid,
                                                  EParticleVariableType type) const {
  return SParticleVarHandle(GetVarHandleDataByType(guid, type));
}

EParticleVariableType CParticleVariablesDescription::GetVariableType(const CGuid& guid) const {
  for (int i = 0; i < mVars.size(); ++i) {
    if (mGuids[i] == guid) {
      return EParticleVariableType(mVars[i].mType);
    }
  }
  return EParticleVariableType(-1);
}

SParticleVarRealHandle CParticleVariablesDescription::GetOnlyReal32Handle() const {
  return SParticleVarRealHandle(GetOnlyVarHandleDataByType(kPVT_Real32));
}

SParticleVarIntHandle CParticleVariablesDescription::GetOnlyInt32Handle() const {
  return SParticleVarIntHandle(GetOnlyVarHandleDataByType(kPVT_Int32));
}

SParticleVarColorHandle CParticleVariablesDescription::GetOnlyColorHandle() const {
  return SParticleVarColorHandle(GetOnlyVarHandleDataByType(kPVT_Color));
}

SParticleVarVector3Handle CParticleVariablesDescription::GetOnlyVector3Handle() const {
  return SParticleVarVector3Handle(GetOnlyVarHandleDataByType(kPVT_Vector3));
}

SParticleVarRotationHandle CParticleVariablesDescription::GetOnlyRotationHandle() const {
  return SParticleVarRotationHandle(GetOnlyVarHandleDataByType(kPVT_Rotation));
}

const float*
CParticleVariablesDescription::GetDefaultReal32(const SParticleVarRealHandle& handle) const {
  return GetRealMemoryFromHandle(handle);
}

const int*
CParticleVariablesDescription::GetDefaultInt32(const SParticleVarIntHandle& handle) const {
  return reinterpret_cast< const int* >(GetRealMemoryFromHandle(handle));
}

const CColor4f16*
CParticleVariablesDescription::GetDefaultColor(const SParticleVarColorHandle& handle) const {
  return reinterpret_cast< const CColor4f16* >(GetRealMemoryFromHandle(handle));
}

const CVector3f*
CParticleVariablesDescription::GetDefaultVector3(const SParticleVarVector3Handle& handle) const {
  return reinterpret_cast< const CVector3f* >(GetRealMemoryFromHandle(handle));
}

const CQuaternion*
CParticleVariablesDescription::GetDefaultRotation(const SParticleVarRotationHandle& handle) const {
  return reinterpret_cast< const CQuaternion* >(GetRealMemoryFromHandle(handle));
}

const NEvaluator::SAddVarAddress*
CParticleVariablesDescription::GetVarAddressFromHandle(const SParticleVarHandle& handle) const {
  return handle.IsValid() ? &mVars[handle.mIdx].mAddress : nullptr;
}

void CParticleVariablesDescription::FinalizeRef(CBuildContext& ctx) {
  for (SVar& var : mVars) {
    var.mAddress = ctx.FinalizeRef(var.mAddress, 0xffff);
  }
}

void CParticleVariablesDescription::InitializeDefaultValues(
    rstl::memory_array< float >& vars) const {
  if (vars.begin() == nullptr || mVars.size() == 0 || mDefaults.get() == nullptr) {
    return;
  }
  for (const SVar& var : mVars) {
    CBasics::FastMemCopy(vars.begin() + var.mAddress.mPlace, GetDefault(var),
                         var.mSize * sizeof(float));
  }
}

CParticleVariables::CParticleVariables()
: mDescription(nullptr) {}

void CParticleVariables::Init(const CParticleVariablesDescription* description,
                              rstl::memory_array< float >& vars) {
  mDescription = description;
  mVars = vars;
  if (description != nullptr && vars.begin() != nullptr) {
    description->InitializeDefaultValues(vars);
  }
}

inline void* CParticleVariables::GetVar(const SParticleVarHandle& handle) const {
  if (mDescription == nullptr) {
    return nullptr;
  }
  const NEvaluator::SAddVarAddress* const address = mDescription->GetVarAddressFromHandle(handle);
  return address != nullptr ? mVars.begin() + address->mPlace : nullptr;
}

const float* CParticleVariables::GetReal32(const SParticleVarRealHandle& handle) const {
  return static_cast< const float* >(GetVar(handle));
}

const int* CParticleVariables::GetInt32(const SParticleVarIntHandle& handle) const {
  return static_cast< const int* >(GetVar(handle));
}

const CColor4f16* CParticleVariables::GetColor(const SParticleVarColorHandle& handle) const {
  return static_cast< const CColor4f16* >(GetVar(handle));
}

const CVector3f* CParticleVariables::GetVector3(const SParticleVarVector3Handle& handle) const {
  return static_cast< const CVector3f* >(GetVar(handle));
}

const CQuaternion* CParticleVariables::GetRotation(const SParticleVarRotationHandle& handle) const {
  return static_cast< const CQuaternion* >(GetVar(handle));
}

void CParticleVariables::BindReal32(const SParticleVarRealHandle& handle, float value) {
  if (float* const var = static_cast< float* >(GetVar(handle))) {
    *var = value;
  }
}

void CParticleVariables::BindInt32(const SParticleVarIntHandle& handle, int value) {
  if (int* const var = static_cast< int* >(GetVar(handle))) {
    *var = value;
  }
}

void CParticleVariables::BindColor(const SParticleVarColorHandle& handle, const CColor4f16& value) {
  if (CColor4f16* const var = static_cast< CColor4f16* >(GetVar(handle))) {
    *var = value;
  }
}

void CParticleVariables::BindVector3(const SParticleVarVector3Handle& handle,
                                     const CVector3f& value) {
  if (CVector3f* const var = static_cast< CVector3f* >(GetVar(handle))) {
    *var = value;
  }
}

void CParticleVariables::BindRotation(const SParticleVarRotationHandle& handle,
                                      const CQuaternion& value) {
  if (CQuaternion* const var = static_cast< CQuaternion* >(GetVar(handle))) {
    *var = value;
  }
}
