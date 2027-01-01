#pragma once

#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CElementKeyframe.hpp"
#include "Kyoto/Particles/CNullElement.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/CSectionedElementData.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "types.h"

// What CParticleDataFactory's functions have in common; the game has all of it inline. The names
// are guesses.
namespace NParticleDataFactoryUtils {

// Whether the element was a constant, which is then in the value and the element gone.
template < typename E, typename T > inline bool TakeConstant(const E& element, T& value) {
  if (element->IsConstant(nullptr) && element->GetConstValue(value)) {
    delete element.get();
    return true;
  }
  return false;
}

// Mostly it isn't a call of the function that does the same.
inline CElementTypeInt ReadIntElement(CBuildContext& ctx, CInputStream& in) {
  const uint id = in.ReadUint32();
  return CParticleDataFactory::GetIntElement(ctx, id, in);
}

// A named element: nobody asks for the name.
inline rstl::string ReadName(CInputStream& in) {
  in.ReadUint32();
  return rstl::string(in);
}

inline NEvaluator::SAddVarAddress AddDefinedVar(CBuildContext& ctx, NEvaluator::EVarContext context,
                                                NEvaluator::EValueType type, int id,
                                                IElement* value) {
  return ctx.VarBuilder(context, 0xffff)->AddDefinedVar(context, type, id, value);
}

// 'PTAV', 'SBAV' and 'SYAV': one of the additional variables of the particle, the sub-particle or
// the system.
inline IElement* ReadAdditionalVar(CBuildContext& ctx, CInputStream& in, uint id,
                                   NEvaluator::EValueType type) {
  const NEvaluator::EVarContext context = id == 'PTAV'   ? NEvaluator::kVC_Particle
                                          : id == 'SBAV' ? NEvaluator::kVC_SubParticle
                                          : id == 'SYAV' ? NEvaluator::kVC_System
                                                         : NEvaluator::EVarContext(-1);
  const uchar index = in.ReadUint8();
  CAddVarBuilder* const vars = ctx.VarBuilder(context, 0xffff);
  return vars->AddRefVar(context, type, vars->GetFirstId(type) + index);
}

// 'VARI', 'VARF' and so on: one of the variables that the effect declares.
inline IElement* ReadDeclaredVar(CBuildContext& ctx, CInputStream& in, EParticleVariableType type) {
  const CGuid guid(in);
  CParticleVariablesDescription* const variables = ctx.mVariables;
  if (variables != nullptr) {
    const SParticleVarHandle handle = variables->GetVarHandleByType(guid, type);
    if (const NEvaluator::SAddVarAddress* address = variables->GetVarAddressFromHandle(handle)) {
      return ctx.VarBuilder(NEvaluator::EVarContext(address->mContext), 0xffff)
          ->AddRefVar(*address);
    }
  }
  return nullptr;
}

// 'SPAI', 'SPAF' and so on: an additional variable of the effect that starts this one.
inline NEvaluator::SAddVarAddress ParentAddress(NEvaluator::EValueType type, uchar index) {
  return NEvaluator::SAddVarAddress(NEvaluator::kVC_System, type,
                                    (signed char)(index > 9 ? 0xff : index));
}

template < typename E >
inline IElement* ReadKeyframes(CBuildContext& ctx, CInputStream& in, NEvaluator::EValueType type) {
  const SKeyframeDataHeader header(in);
  if (header.mTimeType == 2) {
    return new ("NA", nullptr) E(ctx, header, in);
  }
  return new ("NA", nullptr) CNullElement(type);
}

template < typename E >
inline IElement* ReadWholeSwooshKeyframes(CBuildContext& ctx, CInputStream& in) {
  E* const element = new ("NA", nullptr) E(in);
  ctx.x56_ = true;
  return element;
}

inline IElement* ReadElement(CBuildContext& ctx, CInputStream& in, int&) {
  return ReadIntElement(ctx, in).get();
}
inline IElement* ReadElement(CBuildContext& ctx, CInputStream& in, float&) {
  return CParticleDataFactory::GetRealElement(ctx, in).get();
}

// Get...ElementAsConst and LoadEvalAsConstantAndDelete_... inline: the value stays if there is no
// constant.
template < typename E, typename T >
inline void LoadConstant(const rstl::string&, const E& element, T& value) {
  if (element.get() != nullptr) {
    if (element->IsConstant(nullptr)) {
      element->GetConstValue(value);
    }
    delete element.get();
  }
}
inline float ReadRealAsConst(const rstl::string& name, CBuildContext& ctx, CInputStream& in,
                             float usual) {
  const CElementTypeReal element = CParticleDataFactory::GetRealElement(ctx, in);
  float value = usual;
  LoadConstant(name, element, value);
  return value;
}
inline CVector3f ReadVectorAsConst(const rstl::string& name, CBuildContext& ctx, CInputStream& in,
                                   const CVector3f& usual) {
  const CElementTypeVector element = CParticleDataFactory::GetVectorElement(ctx, in);
  CVector3f value = usual;
  LoadConstant(name, element, value);
  return value;
}
inline CQuaternion ReadRotationAsConst(const rstl::string& name, CBuildContext& ctx,
                                       CInputStream& in, const CQuaternion& usual) {
  const CElementTypeRotation element = CParticleDataFactory::GetRotationElement(ctx, in);
  CQuaternion value = usual;
  LoadConstant(name, element, value);
  return value;
}

inline CElementTypeColor ReadColorElement(CBuildContext& ctx, CInputStream& in) {
  return CParticleDataFactory::GetColorElement(ctx, in, NEvaluator::EVarContext(-1));
}
inline CColor4f16 ReadColorAsConst(const rstl::string& name, CBuildContext& ctx, CInputStream& in,
                                   const CColor4f16& usual) {
  const CElementTypeColor element = ReadColorElement(ctx, in);
  CColor4f16 value = usual;
  LoadConstant(name, element, value);
  return value;
}

inline CSectionedElementData::NeedsShuffling ReadShuffling(CInputStream& in) {
  return in.ReadBool() ? CSectionedElementData::kNS_Yes : CSectionedElementData::kNS_No;
}

// One of the variables that water, ray casts and moving emitters set; without an id if the name is
// none of them.
inline NEvaluator::SAddVarAddress FindNamedVar(const rstl::string& name) {
  if (CStringExtras::EquateCaseInsensitive(name, rstl::string_l("Emitter.Velocity"))) {
    return NEvaluator::SAddVarAddress(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x16);
  }
  if (CStringExtras::EquateCaseInsensitive(name, rstl::string_l("Water.Intersect"))) {
    return NEvaluator::SAddVarAddress(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x17);
  }
  if (CStringExtras::EquateCaseInsensitive(name, rstl::string_l("Water.Color"))) {
    return NEvaluator::SAddVarAddress(NEvaluator::kVC_System, NEvaluator::kVT_Color, 0xc);
  }
  if (CStringExtras::EquateCaseInsensitive(name, rstl::string_l("RayCast.SurfaceIntersection"))) {
    return NEvaluator::SAddVarAddress(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x2e);
  }
  if (CStringExtras::EquateCaseInsensitive(name, rstl::string_l("RayCast.SurfaceNormal"))) {
    return NEvaluator::SAddVarAddress(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x2f);
  }
  return NEvaluator::SAddVarAddress();
}

// 'SLCT': an index and the elements that it chooses from.
template < typename E, typename TElement >
inline IElement* ReadSelection(CBuildContext& ctx, CInputStream& in,
                               TElement (*read)(CBuildContext&, CInputStream&)) {
  CElementTypeInt index = ReadIntElement(ctx, in);
  const int count = CParticleDataFactory::GetArraySize(in);
  E* const selection = new ("NA", nullptr) E(index, count);
  for (int i = 0; i < count; ++i) {
    const TElement element = read(ctx, in);
    if (element.get() != nullptr) {
      selection->Add(element);
    }
  }
  return selection;
}

// The two inputs of a random number, or their values when both are constants.
template < typename T > class TRandomInputs {
public:
  inline TRandomInputs()
  : mMin(nullptr)
  , mMax(nullptr)
  , mIsConstant(false)
  , mMinValue(0)
  , mMaxValue(0) {}

  // Never fails.
  virtual bool Read(CBuildContext& ctx, CInputStream& in) {
    mMin = ReadElement(ctx, in, mMinValue);
    mMax = ReadElement(ctx, in, mMaxValue);
    mIsConstant = mMax != nullptr && mMin != nullptr && mMin->IsConstant(nullptr) &&
                  mMax->IsConstant(nullptr) && mMin->GetConstValue(mMinValue) &&
                  mMax->GetConstValue(mMaxValue);
    return true;
  }

  inline void Delete() {
    delete mMin;
    delete mMax;
  }

  IElement* mMin;
  IElement* mMax;
  bool mIsConstant;
  T mMinValue;
  T mMaxValue;
};

// A texture and, after it, how it moves, which nobody uses here.
inline CElementTypeTexture ReadTexture(CBuildContext& ctx, CInputStream& in) {
  bool hasTransform;
  const CElementTypeTexture texture =
      CParticleDataFactory::GetTextureElement(ctx, in, hasTransform);
  if (hasTransform) {
    int wrapMode;
    CParticleDataFactory::GetTextureTransformElement(ctx, in, NEvaluator::kVC_Particle, wrapMode);
  }
  return texture;
}

// Loads what the file names, too.
template < typename T >
inline void SetToken(rstl::optional_object< T >& to, const rstl::optional_object< T >& from) {
  if (from.valid()) {
    to = from;
    to->Lock();
  } else {
    to.clear();
  }
}

} // namespace NParticleDataFactoryUtils
