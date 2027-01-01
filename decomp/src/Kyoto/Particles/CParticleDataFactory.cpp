#include "Kyoto/Particles/CParticleDataFactory.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CAnimatedThresholdingDescription.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CColorElement.hpp"
#include "Kyoto/Particles/CComplexElement.hpp"
#include "Kyoto/Particles/CCustomMaterialUVTransformElement.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CGradientIndexingDescription.hpp"
#include "Kyoto/Particles/CIntElement.hpp"
#include "Kyoto/Particles/CMoverElement.hpp"
#include "Kyoto/Particles/CMoverModifierElement.hpp"
#include "Kyoto/Particles/CParticleEventKeyframeData.hpp"
#include "Kyoto/Particles/CRealElement.hpp"
#include "Kyoto/Particles/CRotationElement.hpp"
#include "Kyoto/Particles/CSectionedElementData.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/CUVElement.hpp"
#include "Kyoto/Particles/CUVTransformElement.hpp"
#include "Kyoto/Particles/CVectorElement.hpp"
#include "Kyoto/Particles/CVectorFieldElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"
#include "Kyoto/Particles/NVectorFieldFormat.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/reserved_vector.hpp"

using namespace NParticleDataFactoryUtils;

// Plain values

uint CParticleDataFactory::GetClassID(CInputStream& in) { return in.ReadUint32(); }

bool CParticleDataFactory::GetBool(CInputStream& in) {
  in.ReadUint32(); // its kind
  return in.ReadBool();
}

int CParticleDataFactory::GetInt(CInputStream& in) { return in.ReadInt32(); }

float CParticleDataFactory::GetReal(CInputStream& in) { return in.ReadReal32(); }

rstl::string CParticleDataFactory::GetString(CInputStream& in) {
  in.ReadUint32();
  return rstl::string(in);
}

CObjectId CParticleDataFactory::GetAssetId(CInputStream& in) { return CObjectId(in); }

int CParticleDataFactory::GetArraySize(CInputStream& in) {
  in.ReadUint32();
  return in.ReadInt32();
}

int CParticleDataFactory::GetCustomElement(CInputStream& in) {
  in.ReadUint32();
  const uint type = in.ReadUint32();
  const uint size = in.ReadUint32();
  if (type == 'BITF') {
    return in.ReadInt32();
  }
  for (uint i = 0; i < size; ++i) {
    in.ReadUint8();
  }
  return 0;
}

bool CParticleDataFactory::DoLegacySystemCheck(CBuildContext& ctx, CInputStream& in) {
  in.ReadUint8();
  return false;
}

void CParticleDataFactory::GetInputHeader(CBuildContext& ctx, CInputStream& in, uint id) {
  switch (in.ReadUint8()) {
  case 0:
    ctx.mVarContext = -1;
    break;
  case 1:
    ctx.mVarContext = NEvaluator::kVC_System;
    break;
  case 2:
    ctx.mVarContext = NEvaluator::kVC_Component;
    break;
  case 3:
    ctx.mVarContext = NEvaluator::kVC_Particle;
    break;
  case 4:
    ctx.mVarContext = -1;
    break;
  case 5:
    ctx.mVarContext = NEvaluator::kVC_SubParticle;
    break;
  }
}

CAABox* CParticleDataFactory::ReadSleepBoundsParticleInput(CBuildContext& ctx, CInputStream& in) {
  in.ReadUint32();
  return new ("NA", nullptr) CAABox(in);
}

// Constants

int CParticleDataFactory::GetIntElementAsConst(const rstl::string& name, CBuildContext& ctx,
                                               CInputStream& in, int usual) {
  CElementTypeInt element = ReadIntElement(ctx, in);
  int value = usual;
  LoadEvalAsConstantAndDelete_Int(ctx, name, element, value);
  return value;
}

float CParticleDataFactory::GetRealElementAsConst(const rstl::string& name, CBuildContext& ctx,
                                                  CInputStream& in, float usual) {
  CElementTypeReal element = GetRealElement(ctx, in);
  float value = usual;
  LoadEvalAsConstantAndDelete_Real(ctx, name, element, value);
  return value;
}

CVector3f CParticleDataFactory::GetVectorElementAsConst(const rstl::string& name,
                                                        CBuildContext& ctx, CInputStream& in,
                                                        const CVector3f& usual) {
  CElementTypeVector element = GetVectorElement(ctx, in);
  CVector3f value = usual;
  LoadEvalAsConstantAndDelete_Vector(ctx, name, element, value);
  return value;
}

CQuaternion CParticleDataFactory::GetRotationElementAsConst(const rstl::string& name,
                                                            CBuildContext& ctx, CInputStream& in,
                                                            const CQuaternion& usual) {
  CElementTypeRotation element = GetRotationElement(ctx, in);
  CQuaternion value = usual;
  LoadEvalAsConstantAndDelete_Rotation(name, ctx, element, value);
  return value;
}

CColor4f16 CParticleDataFactory::GetColorElementAsConst(const rstl::string& name,
                                                        CBuildContext& ctx, CInputStream& in,
                                                        const CColor4f16& usual) {
  CElementTypeColor element = GetColorElement(ctx, in, NEvaluator::EVarContext(-1));
  CColor4f16 value = usual;
  LoadEvalAsConstantAndDelete_Color(name, ctx, element, value);
  return value;
}

template < typename E, typename T >
static inline bool LoadAsConstantAndDelete(E& element, T& value) {
  if (element.get() == nullptr) {
    return false;
  }
  if (element->IsConstant(nullptr)) {
    element->GetConstValue(value);
  }
  delete element.get();
  element = E(nullptr);
  return true;
}

bool CParticleDataFactory::LoadEvalAsConstantAndDelete_Int(CBuildContext& ctx,
                                                           const rstl::string& name,
                                                           CElementTypeInt& element, int& value) {
  return LoadAsConstantAndDelete(element, value);
}

bool CParticleDataFactory::LoadEvalAsConstantAndDelete_Real(CBuildContext& ctx,
                                                            const rstl::string& name,
                                                            CElementTypeReal& element,
                                                            float& value) {
  return LoadAsConstantAndDelete(element, value);
}

bool CParticleDataFactory::LoadEvalAsConstantAndDelete_Vector(CBuildContext& ctx,
                                                              const rstl::string& name,
                                                              CElementTypeVector& element,
                                                              CVector3f& value) {
  return LoadAsConstantAndDelete(element, value);
}

bool CParticleDataFactory::LoadEvalAsConstantAndDelete_Color(const rstl::string& name,
                                                             CBuildContext& ctx,
                                                             CElementTypeColor& element,
                                                             CColor4f16& value) {
  return LoadAsConstantAndDelete(element, value);
}

bool CParticleDataFactory::LoadEvalAsConstantAndDelete_Rotation(const rstl::string& name,
                                                                CBuildContext& ctx,
                                                                CElementTypeRotation& element,
                                                                CQuaternion& value) {
  return LoadAsConstantAndDelete(element, value);
}

// Simpler elements

static inline CElementTypeReal ScaleReal(const CElementTypeReal& element, float factor) {
  if (__builtin_fabsf(factor - 1.f) < 0.00001f) {
    return element;
  }
  return CElementTypeReal(new ("NA", nullptr) CREMultiplyConstant(element, factor));
}

CElementTypeReal CParticleDataFactory::GetIntAsReal(CBuildContext& ctx, CInputStream& in,
                                                    float scale) {
  const uint id = in.ReadUint32();
  if (id == 'ILPT') {
    CElementTypeReal lifetime(new ("NA", nullptr)
                                  CREParticleLifetime(ctx.GetDefaultVarContextTime()));
    CElementTypeReal percent = GetIntAsReal(ctx, in, 0.01f);
    float value = 0.f;
    if (TakeConstant(percent, value)) {
      return CElementTypeReal(new ("NA", nullptr) CREMultiplyConstant(lifetime, value * scale));
    }
    CElementTypeReal result(new ("NA", nullptr) CREMultiply(lifetime, percent));
    if (scale != 1.f) {
      result = CElementTypeReal(new ("NA", nullptr) CREMultiplyConstant(result, scale));
    }
    return result;
  }

  CElementTypeInt element = GetIntElement(ctx, id, in);
  int value = 0;
  if (TakeConstant(element, value)) {
    return CElementTypeReal(new ("NA", nullptr) CREConstant(float(value) * scale));
  }
  CElementTypeReal result(new ("NA", nullptr) CREIntToReal(element));
  if (scale != 1.f) {
    result = CElementTypeReal(new ("NA", nullptr) CREMultiplyConstant(result, scale));
  }
  return result;
}

CElementTypeReal CParticleDataFactory::GetRealMultiply(CBuildContext& ctx, CInputStream& in) {
  CElementTypeReal a(nullptr);
  a = GetRealElement(ctx, in);
  if (a->IsConstant(nullptr)) {
    float value = 0.f;
    if (a->GetConstValue(value)) {
      delete a.get();
      return GetRealMultiplyConst(ctx, in, value);
    }
  }
  CElementTypeReal b = GetRealElement(ctx, in);
  if (b->IsConstant(nullptr)) {
    float value = 0.f;
    if (b->GetConstValue(value)) {
      delete b.get();
      return ScaleReal(a, value);
    }
  }
  return CElementTypeReal(new ("NA", nullptr) CREMultiply(a, b));
}

CElementTypeReal CParticleDataFactory::SetupRealMultiply(CElementTypeReal& a, CElementTypeReal& b) {
  float valueA = 0.f;
  const bool constantA = a->IsConstant(nullptr) && a->GetConstValue(valueA);
  float valueB = 0.f;
  const bool constantB = b->IsConstant(nullptr) && b->GetConstValue(valueB);
  if (constantA && constantB) {
    delete a.get();
    delete b.get();
    return CElementTypeReal(new ("NA", nullptr) CREConstant(valueA * valueB));
  }
  if (constantA) {
    delete a.get();
    return ScaleReal(b, valueA);
  }
  if (constantB) {
    delete b.get();
    return ScaleReal(a, valueB);
  }
  return CElementTypeReal(new ("NA", nullptr) CREMultiply(a, b));
}

CElementTypeReal CParticleDataFactory::GetRealMultiplyConst(CBuildContext& ctx, CInputStream& in,
                                                            float factor) {
  CElementTypeReal element = GetRealElement(ctx, in);
  if (element->IsConstant(nullptr)) {
    float value = 0.f;
    if (element->GetConstValue(value)) {
      delete element.get();
      return CElementTypeReal(new ("NA", nullptr) CREConstant(value * factor));
    }
  }
  return ScaleReal(element, factor);
}

CElementTypeReal CParticleDataFactory::GetRealDivide(CBuildContext& ctx, CInputStream& in) {
  CElementTypeReal a = GetRealElement(ctx, in);
  CElementTypeReal b = GetRealElement(ctx, in);
  return CElementTypeReal(new ("NA", nullptr) CREDivide(a, b));
}

CElementTypeReal
CParticleDataFactory::GetLifetimeTweenElement(CBuildContext& ctx, CInputStream& in,
                                              NEvaluator::EVarContextTime context) {
  CElementTypeReal from = GetRealElement(ctx, in);
  CElementTypeReal to = GetRealElement(ctx, in);
  float fromValue = 0.f;
  float toValue = 0.f;
  if (from->IsConstant(nullptr) && to->IsConstant(nullptr) && from->GetConstValue(fromValue) &&
      to->GetConstValue(toValue)) {
    delete from.get();
    delete to.get();
    return CElementTypeReal(new ("NA", nullptr)
                                CREBlendByLifetimeConstant(context, fromValue, toValue));
  }
  return CElementTypeReal(new ("NA", nullptr) CRELifetimeTween(from, to, context));
}

// Into -180 to 180.
static inline float NormalizeDegrees(float degrees) {
  if (!(__builtin_fabsf(degrees) <= 180.f)) {
    const float rest = degrees + float(int(degrees * 0.0027777778f)) * -360.f;
    const float low = -180.f - rest >= 0.f ? rest + 360.f : rest;
    return rest - 180.f >= 0.f ? rest - 360.f : low;
  }
  return degrees;
}

CElementTypeReal CParticleDataFactory::SetupRotation(CBuildContext& ctx, CInputStream& in) {
  CElementTypeReal element = GetRealElement(ctx, in);
  float value;
  if (TakeConstant(element, value)) {
    if (value == 0.f) {
      return CElementTypeReal(nullptr);
    }
    return CElementTypeReal(new ("NA", nullptr) CREConstant(NormalizeDegrees(value)));
  }
  return CElementTypeReal(new ("NA", nullptr) CREDegreesNormalized(element));
}

CElementTypeReal CParticleDataFactory::SetupLineWidth(CBuildContext& ctx, CInputStream& in) {
  static const float skMinWidth = 0.125f;
  static const float skMaxWidth = 42.5f;

  CElementTypeReal element = GetRealElement(ctx, in);
  float value;
  if (TakeConstant(element, value)) {
    const float atLeast = skMinWidth - value >= 0.f ? skMinWidth : value;
    const float width = atLeast - skMaxWidth >= 0.f ? skMaxWidth : atLeast;
    return CElementTypeReal(new ("NA", nullptr) CREConstant(width));
  }
  CElementTypeReal min(new ("NA", nullptr) CREConstant(skMinWidth));
  CElementTypeReal max(new ("NA", nullptr) CREConstant(skMaxWidth));
  return CElementTypeReal(new ("NA", nullptr) CREClamp(min, max, element));
}

CElementTypeInt CParticleDataFactory::SetupIntMaxConst(CBuildContext& ctx, CInputStream& in,
                                                       int max) {
  CElementTypeInt element = ReadIntElement(ctx, in);
  int value;
  if (element->IsConstant(nullptr) && element->GetConstValue(value)) {
    if (value >= max) {
      return element;
    }
    // The other one stays behind: the game's own mistake.
    return CElementTypeInt(new ("NA", nullptr) CIEConstant(max));
  }
  return CElementTypeInt(new ("NA", nullptr) CIEMaxConstant(element, max));
}

CElementTypeColor CParticleDataFactory::GetColorFromRealChannels(CBuildContext& ctx,
                                                                 CInputStream& in) {
  rstl::reserved_vector< uchar, 4 > channels;
  rstl::reserved_vector< IElement*, 4 > elements;
  float color[4] = {0.f, 0.f, 0.f, 0.f};
  for (int i = 0; i < 4; ++i) {
    CElementTypeReal element = GetRealElement(ctx, in);
    if (!TakeConstant(element, color[i])) {
      elements.push_back(element.get());
      channels.push_back(uchar(i));
    }
  }

  const float red = color[0] <= 0.f ? 0.f : color[0];
  const float green = color[1] <= 0.f ? 0.f : color[1];
  const float blue = color[2] <= 0.f ? 0.f : color[2];
  const float alpha = color[3] <= 0.f ? 0.f : color[3];
  const CColor4f16 constant(red, green, blue, alpha);
  switch (channels.size()) {
  case 0:
    return CElementTypeColor(new ("NA", nullptr) CCEFastConstant(constant));
  case 1: {
    CElementTypeReal value(elements[0]);
    return CElementTypeColor(new ("NA", nullptr) CCEConstant3(constant, channels[0], value));
  }
  case 2: {
    CElementTypeReal value1(elements[0]);
    CElementTypeReal value2(elements[1]);
    return CElementTypeColor(new ("NA", nullptr)
                                 CCEConstant2(constant, channels[0], value1, channels[1], value2));
  }
  case 3: {
    CElementTypeReal value1(elements[0]);
    CElementTypeReal value2(elements[1]);
    CElementTypeReal value3(elements[2]);
    return CElementTypeColor(new ("NA", nullptr) CCEConstant1(
        constant, channels[0], value1, channels[1], value2, channels[2], value3));
  }
  case 4: {
    CElementTypeReal value1(elements[0]);
    CElementTypeReal value2(elements[1]);
    CElementTypeReal value3(elements[2]);
    CElementTypeReal value4(elements[3]);
    return CElementTypeColor(new ("NA", nullptr) CCEConstant(value1, value2, value3, value4));
  }
  default:
    return CElementTypeColor(nullptr);
  }
}

CElementTypeColor CParticleDataFactory::GetLiveUpdateColorFromRealChannels(CBuildContext& ctx,
                                                                           CInputStream& in) {
  return CElementTypeColor(nullptr);
}

// Smaller kinds of elements

CElementTypeMover CParticleDataFactory::GetMoverElement(CBuildContext& ctx, CInputStream& in,
                                                        NEvaluator::EVarContext context,
                                                        ushort component) {
  CMoverElement* element = nullptr;
  switch (in.ReadUint32()) {
  case 'SMOV':
    element = CSimpleMoverElement::LoadFromStream(ctx, in, context, component);
    break;
  case 'SPMV':
    element = CSplineMoverElement::LoadFromStream(ctx, in, context, component);
    break;
  }
  return CElementTypeMover(element);
}

CElementTypeMoverModifier
CParticleDataFactory::GetMoverModifierElement(CBuildContext& ctx, CInputStream& in,
                                              NEvaluator::EVarContext context, ushort component) {
  CMoverModifierElement* first = nullptr;
  CMoverModifierElement* last = nullptr;
  while (true) {
    CMoverModifierElement* next = nullptr;
    switch (in.ReadUint32()) {
    case 'GRAV':
      next = CGravityMoverModifierElement::LoadFromStream(ctx, in, context, component);
      break;
    case 'WIND':
      next = CWindMoverModifierElement::LoadFromStream(ctx, in, context, component);
      break;
    case 'SWRL':
      next = CSwirlMoverModifierElement::LoadFromStream(ctx, in, context, component);
      break;
    case 'CRMM':
      next = CCircleMoverModifierElement::LoadFromStream(ctx, in, context, component);
      break;
    case 'CLSN':
      next = CCollisionMoverModifierElement::LoadFromStream(ctx, in, context, component);
      break;
    }
    if (next == nullptr) {
      return CElementTypeMoverModifier(first);
    }
    if (first == nullptr) {
      first = next;
    }
    if (last != nullptr) {
      last->SetNext(next);
    }
    last = next;
  }
}

CElementTypeComplex CParticleDataFactory::GetComplexElement(CBuildContext& ctx, CInputStream& in) {
  IElement* element = nullptr;
  switch (in.ReadUint32()) {
  case 'KPIN': {
    CElementTypeComplex input = GetComplexElement(ctx, in);
    CComplexKeepInitial* keep = new ("NA", nullptr) CComplexKeepInitial(input);
    keep->RebaseComplexOp(ctx, keep);
    element = keep;
    break;
  }
  case 'RAYC':
    element = CComplexRayCastProxy::LoadFromStream(ctx, in);
    break;
  case 'WPXY': {
    CElementTypeVector position = GetVectorElement(ctx, in);
    CElementTypeVector noSurface = GetVectorElement(ctx, in);
    CElementTypeColor noColor = GetColorElement(ctx, in, NEvaluator::EVarContext(-1));
    const NEvaluator::SAddVarAddress address(NEvaluator::kVC_System, NEvaluator::kVT_Complex, 0);
    const NEvaluator::SAddVarAddress surface = ctx.SystemVarBuilder()->AddDefinedVar(
        NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x17, address);
    const NEvaluator::SAddVarAddress color = ctx.SystemVarBuilder()->AddDefinedVar(
        NEvaluator::kVC_System, NEvaluator::kVT_Color, 0xc, address);
    element = new ("NA", nullptr) CComplexWaterProxy(position, noSurface, noColor, surface, color);
    ctx.SystemVarBuilder()->AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Complex, 0,
                                          element);
    break;
  }
  }
  return CElementTypeComplex(element);
}

CElementTypeVectorField CParticleDataFactory::GetVectorFieldElement(CBuildContext& ctx,
                                                                    CInputStream& in) {
  IElement* element = nullptr;
  if (in.ReadUint32() == 'VECF') {
    const rstl::optional_object< CToken > token = GetVectorFieldToken(ctx, in);
    if (token.valid()) {
      element = new ("NA", nullptr) CVectorFieldElement(*token);
    }
  }
  return CElementTypeVectorField(element);
}

CElementTypeTextureTransform
CParticleDataFactory::GetTextureTransformElement(CBuildContext& ctx, CInputStream& in,
                                                 NEvaluator::EVarContext context, int& wrapMode) {
  IElement* element = nullptr;
  if (in.ReadUint32() == 'TRST') {
    CElementTypeReal offsetX = GetRealElement(ctx, in);
    CElementTypeReal offsetY = GetRealElement(ctx, in);
    CElementTypeReal scaleX = GetRealElement(ctx, in);
    CElementTypeReal scaleY = GetRealElement(ctx, in);
    CElementTypeReal rotation = GetRealElement(ctx, in);
    wrapMode = in.ReadInt32();
    element = new ("NA", nullptr)
        CUVTransformAddtlVarAddr(ctx, context, offsetX, offsetY, scaleX, scaleY, rotation);
  }
  return CElementTypeTextureTransform(element);
}

CElementTypeCustomMaterialTextureTransform
CParticleDataFactory::GetCustomMaterialTextureTransformElement(CBuildContext& ctx,
                                                               CInputStream& in) {
  IElement* element = nullptr;
  if (in.ReadUint32() == 'TRSS') {
    element = CCustomMaterialUVTransformElement::LoadFromStream(ctx, in);
  }
  return CElementTypeCustomMaterialTextureTransform(element);
}

CElementTypeEmitter CParticleDataFactory::GetEmitterElement(CBuildContext& ctx, CInputStream& in) {
  bool isKeyframed;
  return GetEmitterElement(ctx, in, isKeyframed);
}

IElement* CParticleDataFactory::ReadCurlNoiseVectorParticleEvaluator(CBuildContext& ctx,
                                                                     CInputStream& in) {
  in.ReadUint8();
  const uchar plane = in.ReadUint8();
  CElementTypeVectorField field = GetVectorFieldElement(ctx, in);
  CElementTypeVector position = GetVectorElement(ctx, in);
  CElementTypeReal scale = GetRealElement(ctx, in);
  CElementTypeInt octaves = ReadIntElement(ctx, in);
  CElementTypeReal persistence = GetRealElement(ctx, in);
  CElementTypeVector offset = GetVectorElement(ctx, in);
  if (plane != 0 || octaves.get() != nullptr) {
    delete field.get();
    field = CElementTypeVectorField(nullptr);
  }

  IElement* element = nullptr;
  switch (plane) {
  case 0:
    if (octaves.get() != nullptr) {
      element = new ("NA", nullptr)
          CVECurlNoise_PerlinOctave3d(position, scale, octaves, persistence, offset);
    } else {
      element = new ("NA", nullptr) CVECurlNoise_Perlin3d(position, scale, offset, field);
    }
    break;
  case 1:
    if (octaves.get() != nullptr) {
      element = new ("NA", nullptr)
          CVECurlNoise_PerlinOctave2dSliceXY(position, scale, octaves, persistence, offset);
    } else {
      element = new ("NA", nullptr) CVECurlNoise_Perlin2dSliceXY(position, scale, offset);
    }
    break;
  case 2:
    if (octaves.get() != nullptr) {
      element = new ("NA", nullptr)
          CVECurlNoise_PerlinOctave2dSliceXZ(position, scale, octaves, persistence, offset);
    } else {
      element = new ("NA", nullptr) CVECurlNoise_Perlin2dSliceXZ(position, scale, offset);
    }
    break;
  case 3:
    if (octaves.get() != nullptr) {
      element = new ("NA", nullptr)
          CVECurlNoise_PerlinOctave2dSliceYZ(position, scale, octaves, persistence, offset);
    } else {
      element = new ("NA", nullptr) CVECurlNoise_Perlin2dSliceYZ(position, scale, offset);
    }
    break;
  }
  return element;
}

// Variables

rstl::single_ptr< IElement > CParticleDataFactory::ReadAdditionalVariableReferenceParticleEvaluator(
    CBuildContext& ctx, CInputStream& in, const uint& id, NEvaluator::EValueType type) {
  NEvaluator::EVarContext context;
  switch (id) {
  case 'PTAV':
    context = NEvaluator::kVC_Particle;
    break;
  case 'SBAV':
    context = NEvaluator::kVC_SubParticle;
    break;
  case 'SYAV':
    context = NEvaluator::kVC_System;
    break;
  default:
    context = NEvaluator::EVarContext(-1);
    break;
  }
  const uchar index = in.ReadUint8();
  CAddVarBuilder* vars = ctx.VarBuilder(context, 0xffff);
  return rstl::single_ptr< IElement >(
      vars->AddRefVar(context, type, vars->GetFirstId(type) + index));
}

rstl::single_ptr< IElement >
CParticleDataFactory::SetupCameraInSystemSpaceEvaluator(CBuildContext& ctx) {
  NEvaluator::SAddVarAddress address = ctx.mAddresses[0];
  if (!address.mHasId) {
    CElementTypeVector camera(new ("NA", nullptr) CVECameraPositionInSystemSpace);
    address = ctx.SystemVarBuilder()->AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector,
                                                    0x33, camera.get());
    ctx.mAddresses[0] = address;
  }
  return rstl::single_ptr< IElement >(
      ctx.VarBuilder(NEvaluator::EVarContext(address.mContext), 0xffff)->AddRefVar(address));
}

NEvaluator::SAddVarAddress CParticleDataFactory::SetupOrientationVectorVariable(
    CBuildContext& ctx, NEvaluator::EVarContext context, CElementTypeVector&& orientation) {
  if (ctx.mAddresses[1].mHasId) {
    return ctx.mAddresses[1];
  }
  CElementTypeVector value = orientation;
  orientation = CElementTypeVector(nullptr);
  return AddDefinedVar(ctx, context, NEvaluator::kVT_Vector, 0x32, value.get());
}

void CParticleDataFactory::ReadAdditionalVariablesParticleInput(CBuildContext& ctx,
                                                                CInputStream& in,
                                                                NEvaluator::EVarContext context) {
  in.ReadUint32();
  CAddVarBuilder* vars = ctx.VarBuilder(context, 0xffff);
  const int ints = in.ReadUint8();
  const int reals = in.ReadUint8();
  const int vectors = in.ReadUint8();
  const int colors = in.ReadUint8();
  const int rotations = in.ReadUint8();
  if (ints != 0) {
    vars->mFirstIds[0] = vars->mNextIntId;
    vars->mNextIntId += ints;
  }
  if (reals != 0) {
    vars->mFirstIds[1] = vars->mNextRealId;
    vars->mNextRealId += reals;
  }
  if (vectors != 0) {
    vars->mFirstIds[2] = vars->mNextVectorId;
    vars->mNextVectorId += vectors;
  }
  if (colors != 0) {
    vars->mFirstIds[3] = vars->mNextColorId;
    vars->mNextColorId += colors;
  }
  if (rotations != 0) {
    vars->mFirstIds[4] = vars->mNextRotationId;
    vars->mNextRotationId += rotations;
  }

  if (ints != 0) {
    const int first = vars->mFirstIds[0];
    for (int i = 0; i < ints; ++i) {
      AddDefinedVar(ctx, context, NEvaluator::kVT_Int, first + i, ReadIntElement(ctx, in).get());
    }
  }
  if (reals != 0) {
    const int first = vars->mFirstIds[1];
    for (int i = 0; i < reals; ++i) {
      AddDefinedVar(ctx, context, NEvaluator::kVT_Real, first + i, GetRealElement(ctx, in).get());
    }
  }
  if (vectors != 0) {
    const int first = vars->mFirstIds[2];
    for (int i = 0; i < vectors; ++i) {
      AddDefinedVar(ctx, context, NEvaluator::kVT_Vector, first + i,
                    GetVectorElement(ctx, in).get());
    }
  }
  if (colors != 0) {
    const int first = vars->mFirstIds[3];
    for (int i = 0; i < colors; ++i) {
      AddDefinedVar(ctx, context, NEvaluator::kVT_Color, first + i,
                    GetColorElement(ctx, in, context).get());
    }
  }
  if (rotations != 0) {
    const int first = vars->mFirstIds[4];
    for (int i = 0; i < rotations; ++i) {
      AddDefinedVar(ctx, context, NEvaluator::kVT_Rotation, first + i,
                    GetRotationElement(ctx, in).get());
    }
  }
}

void CParticleDataFactory::SetUpShuffledIndexing(CBuildContext& ctx, int count,
                                                 CIndexShuffler& shuffler) {
  const int used = count > 1 ? count : 1;
  int words = uchar(used) >> 5;
  if ((used & 0x1f) != 0) {
    ++words;
  }
  const NEvaluator::SAddVarAddress address = ctx.SystemVarBuilder()->AddDefinedVar(
      NEvaluator::kVC_System, NEvaluator::kVT_Int, 0xb, nullptr, words);
  shuffler.mCount = uchar(used);
  shuffler.mUsed = address;
}

// Inputs of several elements

static inline NEvaluator::EVarContext GetSpaceAfterStart(const CElementTypeReal& element) {
  return element->IsConstantAfterStart(nullptr) ? NEvaluator::kVC_System : NEvaluator::kVC_Particle;
}

// They have such textures of their own kind of particle.
static inline bool HasCustomTextures(const CBuildContext& ctx) {
  return ctx.mDescription->mType == NParticle::kPT_Element &&
         static_cast< const CGenDescription* >(ctx.mDescription)->mParticle.mPrimitiveType ==
             NParticle::kPrT_Model;
}

void CParticleDataFactory::ReadAnimatedThresholdingParticleInput(
    CBuildContext& ctx, CInputStream& in,
    rstl::single_ptr< CAnimatedThresholdingDescription >& description) {
  in.ReadUint32();
  bool hasTransform;
  CElementTypeTexture texture = GetTextureElement(ctx, in, hasTransform);
  int wrapMode = -1;
  CElementTypeTextureTransform transform(nullptr);
  if (hasTransform) {
    transform = GetTextureTransformElement(ctx, in, NEvaluator::kVC_Particle, wrapMode);
  }
  CElementTypeReal fadeIn = GetRealElement(ctx, in);
  CElementTypeReal fadeOut = GetRealElement(ctx, in);
  CElementTypeReal softness = GetRealElement(ctx, in);
  if (!HasCustomTextures(ctx) && texture.get() == nullptr) {
    transform.reset(nullptr);
    delete fadeIn.get();
    delete fadeOut.get();
    delete softness.get();
    return;
  }

  const NEvaluator::SAddVarAddress fadeInVar =
      AddDefinedVar(ctx, GetSpaceAfterStart(fadeIn), NEvaluator::kVT_Real, 0x13, fadeIn.get());
  const NEvaluator::SAddVarAddress fadeOutVar =
      AddDefinedVar(ctx, GetSpaceAfterStart(fadeOut), NEvaluator::kVT_Real, 0x14, fadeOut.get());
  const NEvaluator::SAddVarAddress softnessVar = ctx.SystemVarBuilder()->AddDefinedVar(
      NEvaluator::kVC_System, NEvaluator::kVT_Real, 0x15, softness.get());
  description.reset(new ("NA", nullptr) CAnimatedThresholdingDescription(
      texture, transform, wrapMode, fadeInVar, fadeOutVar, softnessVar));
}

template < typename T >
static inline void ReadGradientIndexing(CBuildContext& ctx, CInputStream& in, int id,
                                        rstl::single_ptr< T >& description) {
  in.ReadUint32();
  bool hasTransform;
  CElementTypeTexture gradient = CParticleDataFactory::GetTextureElement(ctx, in, hasTransform);
  int wrapMode = -1;
  CElementTypeTextureTransform transform(nullptr);
  if (hasTransform) {
    transform = CParticleDataFactory::GetTextureTransformElement(ctx, in, NEvaluator::kVC_Particle,
                                                                 wrapMode);
  }
  CElementTypeReal row = CParticleDataFactory::GetRealElement(ctx, in);
  if (row.get() == nullptr) {
    row = CElementTypeReal(new ("NA", nullptr) CREConstant(0.f));
  }
  if (!HasCustomTextures(ctx) && gradient.get() == nullptr) {
    delete transform.get();
    transform = CElementTypeTextureTransform(nullptr);
    delete row.get();
    return;
  }

  const NEvaluator::SAddVarAddress rowVar =
      AddDefinedVar(ctx, GetSpaceAfterStart(row), NEvaluator::kVT_Real, id, row.get());
  description.reset(new ("NA", nullptr) T(gradient, transform, wrapMode, rowVar));
}

void CParticleDataFactory::ReadColorIndexingParticleInput(
    CBuildContext& ctx, CInputStream& in,
    rstl::single_ptr< CColorIndexingDescription >& description) {
  ReadGradientIndexing(ctx, in, 0x16, description);
}

void CParticleDataFactory::ReadOpacityIndexingParticleInput(
    CBuildContext& ctx, CInputStream& in,
    rstl::single_ptr< COpacityIndexingDescription >& description) {
  ReadGradientIndexing(ctx, in, 0x17, description);
}

rstl::single_ptr< CParticleSystemAudioEventsDescription >
CParticleDataFactory::ReadAudioEventsParticleInput(CBuildContext& ctx, CInputStream& in) {
  const int firstLoopFrame = in.ReadInt32();
  in.ReadInt32();
  const int count = in.ReadInt32();
  rstl::single_ptr< CParticleSystemAudioEventsDescription > description(
      new ("NA", nullptr) CParticleSystemAudioEventsDescription);
  rstl::vector< rstl::single_ptr< CParticleEventKeyframeData > >& events = description->mEvents;
  events.reserve(count);
  for (int i = 0; i < count; ++i) {
    events.push_back(rstl::single_ptr< CParticleEventKeyframeData >(
        new ("NA", nullptr) CParticleEventKeyframeData(ctx, firstLoopFrame, in)));
  }
  return description;
}

// Other files

rstl::optional_object< CToken > CParticleDataFactory::GetToken(CBuildContext& ctx, CInputStream& in,
                                                               uint type) {
  const CObjectId id = GetAssetId(in);
  if (id == gkInvalidAssetId) {
    return {};
  }
  return ctx.GetToken(CObjectTag(type, id, ctx.mTag.GetRequester(), nullptr));
}

CToken* CParticleDataFactory::GetTextureToken(CBuildContext& ctx, CInputStream& in) {
  const rstl::optional_object< CToken > token = GetToken(ctx, in, 'TXTR');
  return token.valid() ? new ("NA", nullptr) CToken(*token) : nullptr;
}

rstl::optional_object< CToken > CParticleDataFactory::GetModelToken(CBuildContext& ctx,
                                                                    CInputStream& in) {
  const CObjectId id = GetAssetId(in);
  if (id == gkInvalidAssetId) {
    return {};
  }
  return ctx.GetToken(NModelFormat::build_model_tag(id, ctx.mTag.GetRequester()));
}

rstl::optional_object< CToken > CParticleDataFactory::GetVectorFieldToken(CBuildContext& ctx,
                                                                          CInputStream& in) {
  const CObjectId id = GetAssetId(in);
  if (id == gkInvalidAssetId) {
    return {};
  }
  return ctx.GetToken(NVectorFieldFormat::build_tag(id, ctx.mTag.GetRequester()));
}

template < typename T >
static inline rstl::optional_object< TToken< T > > GetTypedToken(CBuildContext& ctx,
                                                                 CInputStream& in, uint type) {
  const rstl::optional_object< CToken > token = CParticleDataFactory::GetToken(ctx, in, type);
  if (!token.valid()) {
    return {};
  }
  return TToken< T >(*token);
}

rstl::optional_object< TToken< CGenDescription > >
CParticleDataFactory::GetChildGeneratorDesc(CBuildContext& ctx, CInputStream& in) {
  return GetTypedToken< CGenDescription >(ctx, in, CGenDescription::ResType());
}

rstl::optional_object< TToken< CSwooshDescription > >
CParticleDataFactory::GetSwooshGeneratorDesc(CBuildContext& ctx, CInputStream& in) {
  return GetTypedToken< CSwooshDescription >(ctx, in, CSwooshDescription::ResType());
}

rstl::optional_object< TToken< CAudioSoundEffect > >
CParticleDataFactory::GetSoundEffectToken(CBuildContext& ctx, CInputStream& in) {
  return GetTypedToken< CAudioSoundEffect >(ctx, in, CAudioSoundEffect::ResType());
}

// Where variables belong

NEvaluator::EVarContext
CParticleDataFactory::GetStorageGranularityForInputGranularity(IElement* element,
                                                               NEvaluator::EVarContext usual) {
  if (element->IsConstant(nullptr)) {
    return NEvaluator::kVC_System;
  }

  // What only changes with the effect
  switch (element->GetType()) {
  case NEvaluator::kET_IEKeyframeEmitter:
    if (static_cast< const CElementKeyframeBase< int >* >(element)->GetTimeSpace() ==
        NParticle::kKTT_Emitter) {
      return NEvaluator::kVC_System;
    }
    break;
  case NEvaluator::kET_REKeyframeEmitter:
    if (static_cast< const CElementKeyframeBase< float >* >(element)->GetTimeSpace() ==
        NParticle::kKTT_Emitter) {
      return NEvaluator::kVC_System;
    }
    break;
  case NEvaluator::kET_CEKeyframeEmitter:
    if (static_cast< const CElementKeyframeBase< CColor4f16 >* >(element)->GetTimeSpace() ==
        NParticle::kKTT_Emitter) {
      return NEvaluator::kVC_System;
    }
    break;
  case NEvaluator::kET_VEKeyframeEmitter:
    if (static_cast< const CVEKeyframeEmitter* >(element)->GetTimeSpace() ==
        NParticle::kKTT_Emitter) {
      return NEvaluator::kVC_System;
    }
    break;
  case NEvaluator::kET_IEAdditionalValue:
  case NEvaluator::kET_REAdditionalValue:
  case NEvaluator::kET_VEAdditionalValue:
  case NEvaluator::kET_CEAdditionalValue:
  case NEvaluator::kET_ERotationAdditionalValue:
    if (static_cast< const CElementAddVar* >(element)->GetAddress().mContext ==
        NEvaluator::kVC_System) {
      return NEvaluator::kVC_System;
    }
    break;
  case NEvaluator::kET_IEParentAdditionalValue:
  case NEvaluator::kET_REParentAdditionalValue:
  case NEvaluator::kET_VEParentAdditionalValue:
  case NEvaluator::kET_CEParentAdditionalValue:
  case NEvaluator::kET_ERotationParentAdditionalValue:
  case NEvaluator::kET_IETopmostAdditionalValue:
  case NEvaluator::kET_RETopmostAdditionalValue:
  case NEvaluator::kET_VETopmostAdditionalValue:
  case NEvaluator::kET_CETopmostAdditionalValue:
  case NEvaluator::EType(0x82):
    return NEvaluator::kVC_System;
  default:
    break;
  }

  // What only changes with the particle
  if (usual == NEvaluator::kVC_SubParticle) {
    switch (element->GetType()) {
    case NEvaluator::kET_IEAdditionalValue:
    case NEvaluator::kET_REAdditionalValue:
    case NEvaluator::kET_VEAdditionalValue:
    case NEvaluator::kET_CEAdditionalValue:
    case NEvaluator::kET_ERotationAdditionalValue:
      if (static_cast< const CElementAddVar* >(element)->GetAddress().mContext ==
          NEvaluator::kVC_Particle) {
        return NEvaluator::kVC_Particle;
      }
      break;
    case NEvaluator::kET_IEKeyframeEmitter:
    case NEvaluator::EType(0x3c):
    case NEvaluator::EType(0xdd):
      if (static_cast< const CElementKeyframeBase< int >* >(element)->GetTimeSpace() ==
          NParticle::kKTT_Particle) {
        return NEvaluator::kVC_Particle;
      }
      break;
    case NEvaluator::kET_VEKeyframeEmitter:
      if (static_cast< const CVEKeyframeEmitter* >(element)->GetTimeSpace() ==
          NParticle::kKTT_Particle) {
        return NEvaluator::kVC_Particle;
      }
      break;
    case NEvaluator::kET_IEKeyframeWholeSwoosh:
    case NEvaluator::kET_REKeyframeWholeSwoosh:
    case NEvaluator::kET_VEKeyframeWholeSwoosh:
    case NEvaluator::kET_CEKeyframeWholeSwoosh:
      return NEvaluator::kVC_Particle;
    default:
      break;
    }
  }
  return usual;
}

NEvaluator::EVarContext
CParticleDataFactory::GetIntensityVariableSpace(CElementTypeReal& intensity) {
  return intensity->IsConstant(nullptr) ? NEvaluator::kVC_System : NEvaluator::kVC_Particle;
}

NEvaluator::EVarContext
CParticleDataFactory::GetAlphaArrayTextureSliceVariableSpace(CElementTypeTexture& texture) {
  bool constant;
  switch (texture->GetType()) {
  case NEvaluator::kET_UVEAnimFlipBookTexture:
    return NEvaluator::kVC_Particle;
  case NEvaluator::kET_UVETextureFlipBook:
    constant = static_cast< const CUVETextureFlipBook* >(texture.get())
                   ->GetPercent()
                   ->IsConstant(texture.get());
    break;
  default:
    constant = texture->IsConstant(nullptr);
    break;
  }
  return constant ? NEvaluator::kVC_System : NEvaluator::kVC_Particle;
}

int CParticleDataFactory::ConvertWaterSortMode(NParticle::EWaterSortMode mode) {
  switch (mode) {
  case NParticle::kWSM_Unknown1:
    return 5;
  case NParticle::kWSM_Unknown2:
    return 1;
  default:
    return 0;
  }
}

void CParticleDataFactory::ModifyIntElementForStorage(CElementTypeInt& element, CBuildContext& ctx,
                                                      NEvaluator::EVarContext context,
                                                      ushort component) {
  CAddVarBuilder* vars = ctx.VarBuilder(context, component);
  const NEvaluator::SAddVarAddress address =
      vars->AddDefinedVar(context, NEvaluator::kVT_Int, vars->NewIntId(), element.get());
  element = CElementTypeInt(new ("NA", nullptr) CIEAdditionalValue(address, component));
}

void CParticleDataFactory::ModifyRealElementForStorage(CElementTypeReal& element,
                                                       CBuildContext& ctx,
                                                       NEvaluator::EVarContext context,
                                                       ushort component) {
  CAddVarBuilder* vars = ctx.VarBuilder(context, component);
  const NEvaluator::SAddVarAddress address =
      vars->AddDefinedVar(context, NEvaluator::kVT_Real, vars->NewRealId(), element.get());
  element = CElementTypeReal(new ("NA", nullptr) CREAdditionalValue(address, component));
}

void CParticleDataFactory::ModifyVectorElementForStorage(CElementTypeVector& element,
                                                         CBuildContext& ctx,
                                                         NEvaluator::EVarContext context,
                                                         ushort component) {
  CAddVarBuilder* vars = ctx.VarBuilder(context, component);
  const NEvaluator::SAddVarAddress address =
      vars->AddDefinedVar(context, NEvaluator::kVT_Vector, vars->NewVectorId(), element.get());
  element = CElementTypeVector(new ("NA", nullptr) CVEAdditionalValue(address, component));
}

void CParticleDataFactory::ModifyColorElementForStorage(CElementTypeColor& element,
                                                        CBuildContext& ctx,
                                                        NEvaluator::EVarContext context,
                                                        ushort component) {
  CAddVarBuilder* vars = ctx.VarBuilder(context, component);
  const NEvaluator::SAddVarAddress address =
      vars->AddDefinedVar(context, NEvaluator::kVT_Color, vars->NewColorId(), element.get());
  element = CElementTypeColor(new ("NA", nullptr) CCEAdditionalValue(address, component));
}

void CParticleDataFactory::ModifyRotationElementForStorage(CElementTypeRotation& element,
                                                           CBuildContext& ctx,
                                                           NEvaluator::EVarContext context,
                                                           ushort component) {
  CAddVarBuilder* vars = ctx.VarBuilder(context, component);
  const NEvaluator::SAddVarAddress address =
      vars->AddDefinedVar(context, NEvaluator::kVT_Rotation, vars->NewRotationId(), element.get());
  element = CElementTypeRotation(new ("NA", nullptr) CERotationAdditionalValue(address, component));
}

IElement* CParticleDataFactory::GetModifiedElementForStorage(IElement* element, CBuildContext& ctx,
                                                             NEvaluator::EVarContext context,
                                                             ushort component) {
  switch (element->GetValueType()) {
  case NEvaluator::kVT_Int: {
    CElementTypeInt value(element);
    ModifyIntElementForStorage(value, ctx, context, component);
    return value.get();
  }
  case NEvaluator::kVT_Real: {
    CElementTypeReal value(element);
    ModifyRealElementForStorage(value, ctx, context, component);
    return value.get();
  }
  case NEvaluator::kVT_Vector: {
    CElementTypeVector value(element);
    ModifyVectorElementForStorage(value, ctx, context, component);
    return value.get();
  }
  case NEvaluator::kVT_Rotation: {
    CElementTypeRotation value(element);
    ModifyRotationElementForStorage(value, ctx, context, component);
    return value.get();
  }
  case NEvaluator::kVT_Color: {
    CElementTypeColor value(element);
    ModifyColorElementForStorage(value, ctx, context, component);
    return value.get();
  }
  default:
    return nullptr;
  }
}

bool CParticleDataFactory::ModifyElementForStorage(IElement** element, bool& modified,
                                                   CBuildContext& ctx,
                                                   NEvaluator::EVarContext context,
                                                   ushort component) {
  IElement* old = *element;
  bool result;
  if (old->GetIsInitialOnly()) {
    IElement* parent = old->GetDep()->GetParent();
    IElement* changed = GetModifiedElementForStorage(old, ctx, context, component);
    result = changed->Compile(ctx, parent);
    if (parent != nullptr) {
      result = parent->GetDep() != nullptr && parent->GetDep()->SwappedInput_Icky(old, changed);
    }
    *element = changed;
  } else {
    if (old->GetIsConstant()) {
      return true;
    }
    result = old->ModifyInputsForStorage(ctx, context, component);
    if (!result) {
      return result;
    }
  }
  modified = true;
  return result;
}
