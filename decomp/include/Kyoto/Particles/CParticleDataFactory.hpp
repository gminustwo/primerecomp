#pragma once

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAABox;
class CAnimatedThresholdingDescription;
class CAudioSoundEffect;
class CBuildContext;
class CColor4f16;
class CColorIndexingDescription;
class CGenDescription;
class CIndexShuffler;
class CInputStream;
class CModel;
class CObjectTag;
class COpacityIndexingDescription;
class CParticleSystemAudioEventsDescription;
class CQuaternion;
class CSwooshDescription;
class CVector3f;
class CVectorField;
class IObj;
class IObjectStore;

// Reads the elements of an effect from its file.
class CParticleDataFactory {
public:
  enum ELoadChildren { kLC_No, kLC_Yes };
  typedef CParticleDescription* const (*TLoadGeneratorDesc)(CBuildContext& ctx, CInputStream& in);

  static const CFactoryFnReturn ElementGenFactory(const CObjectTag& tag,
                                                  const rstl::auto_ptr< uchar >& data, int size,
                                                  IObjectStore* store);
  static CGenDescription* LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in,
                                            ELoadChildren loadChildren);
  static bool CreateGPSM(CBuildContext& ctx, CInputStream& in, CGenDescription* description,
                         const CObjectId& id);
  static void LoadChildren(CBuildContext& ctx, CInputStream& in, CGenDescription* description);
  static void SetElectric2LoadGeneratorDescFunc(TLoadGeneratorDesc load);
  static bool DoLegacySystemCheck(CBuildContext& ctx, CInputStream& in);
  static void GetInputHeader(CBuildContext& ctx, CInputStream& in, uint id);

  // Plain values.
  static uint GetClassID(CInputStream& in);
  static bool GetBool(CInputStream& in);
  static int GetInt(CInputStream& in);
  static float GetReal(CInputStream& in);
  static rstl::string GetString(CInputStream& in);
  static CObjectId GetAssetId(CInputStream& in);
  static int GetArraySize(CInputStream& in);
  static int GetCustomElement(CInputStream& in);

  static CElementTypeBool GetBoolElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeInt GetIntElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeInt GetIntElement(CBuildContext& ctx, const uint& id, CInputStream& in);
  static CElementTypeReal GetRealElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeVector GetVectorElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeRotation GetRotationElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeColor GetColorElement(CBuildContext& ctx, CInputStream& in,
                                           NEvaluator::EVarContext context);
  static CElementTypeTexture GetTextureElement(CBuildContext& ctx, CInputStream& in,
                                               bool& hasTransform);
  static CElementTypeTextureTransform GetTextureTransformElement(CBuildContext& ctx,
                                                                 CInputStream& in,
                                                                 NEvaluator::EVarContext context,
                                                                 int& wrapMode);
  static CElementTypeCustomMaterialTextureTransform
  GetCustomMaterialTextureTransformElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeModel GetModelElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeEmitter GetEmitterElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeEmitter GetEmitterElement(CBuildContext& ctx, CInputStream& in,
                                               bool& isKeyframed);
  static CElementTypeVelocityMod GetModVectorElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeMover GetMoverElement(CBuildContext& ctx, CInputStream& in,
                                           NEvaluator::EVarContext context, ushort component);
  static CElementTypeMoverModifier GetMoverModifierElement(CBuildContext& ctx, CInputStream& in,
                                                           NEvaluator::EVarContext context,
                                                           ushort component);
  static CElementTypeComplex GetComplexElement(CBuildContext& ctx, CInputStream& in);
  static CElementTypeVectorField GetVectorFieldElement(CBuildContext& ctx, CInputStream& in);

  // The value of a constant element, or the usual one.
  static int GetIntElementAsConst(const rstl::string& name, CBuildContext& ctx, CInputStream& in,
                                  int usual);
  static float GetRealElementAsConst(const rstl::string& name, CBuildContext& ctx, CInputStream& in,
                                     float usual);
  static CVector3f GetVectorElementAsConst(const rstl::string& name, CBuildContext& ctx,
                                           CInputStream& in, const CVector3f& usual);
  static CQuaternion GetRotationElementAsConst(const rstl::string& name, CBuildContext& ctx,
                                               CInputStream& in, const CQuaternion& usual);
  static CColor4f16 GetColorElementAsConst(const rstl::string& name, CBuildContext& ctx,
                                           CInputStream& in, const CColor4f16& usual);
  // The element is gone afterward; whether there was one.
  static bool LoadEvalAsConstantAndDelete_Int(CBuildContext& ctx, const rstl::string& name,
                                              CElementTypeInt& element, int& value);
  static bool LoadEvalAsConstantAndDelete_Real(CBuildContext& ctx, const rstl::string& name,
                                               CElementTypeReal& element, float& value);
  static bool LoadEvalAsConstantAndDelete_Vector(CBuildContext& ctx, const rstl::string& name,
                                                 CElementTypeVector& element, CVector3f& value);
  static bool LoadEvalAsConstantAndDelete_Color(const rstl::string& name, CBuildContext& ctx,
                                                CElementTypeColor& element, CColor4f16& value);
  static bool LoadEvalAsConstantAndDelete_Rotation(const rstl::string& name, CBuildContext& ctx,
                                                   CElementTypeRotation& element,
                                                   CQuaternion& value);

  // Several elements made into a simpler one.
  static CElementTypeReal GetIntAsReal(CBuildContext& ctx, CInputStream& in, float scale);
  static CElementTypeReal GetRealMultiply(CBuildContext& ctx, CInputStream& in);
  static CElementTypeReal GetRealMultiplyConst(CBuildContext& ctx, CInputStream& in, float factor);
  static CElementTypeReal GetRealDivide(CBuildContext& ctx, CInputStream& in);
  static CElementTypeReal GetLifetimeTweenElement(CBuildContext& ctx, CInputStream& in,
                                                  NEvaluator::EVarContextTime context);
  static CElementTypeReal SetupRealMultiply(CElementTypeReal& a, CElementTypeReal& b);
  static CElementTypeReal SetupRotation(CBuildContext& ctx, CInputStream& in);
  static CElementTypeReal SetupLineWidth(CBuildContext& ctx, CInputStream& in);
  static CElementTypeInt SetupIntMaxConst(CBuildContext& ctx, CInputStream& in, int max);
  static CElementTypeColor GetColorFromRealChannels(CBuildContext& ctx, CInputStream& in);
  static CElementTypeColor GetLiveUpdateColorFromRealChannels(CBuildContext& ctx, CInputStream& in);

  // The first two give what refers to the variable.
  static rstl::single_ptr< IElement >
  ReadAdditionalVariableReferenceParticleEvaluator(CBuildContext& ctx, CInputStream& in,
                                                   const uint& id, NEvaluator::EValueType type);
  static rstl::single_ptr< IElement > SetupCameraInSystemSpaceEvaluator(CBuildContext& ctx);
  static NEvaluator::SAddVarAddress
  SetupOrientationVectorVariable(CBuildContext& ctx, NEvaluator::EVarContext context,
                                 CElementTypeVector&& orientation);
  static IElement* ReadCurlNoiseVectorParticleEvaluator(CBuildContext& ctx, CInputStream& in);
  static void ReadAdditionalVariablesParticleInput(CBuildContext& ctx, CInputStream& in,
                                                   NEvaluator::EVarContext context);
  static void ReadAnimatedThresholdingParticleInput(
      CBuildContext& ctx, CInputStream& in,
      rstl::single_ptr< CAnimatedThresholdingDescription >& description);
  static void
  ReadColorIndexingParticleInput(CBuildContext& ctx, CInputStream& in,
                                 rstl::single_ptr< CColorIndexingDescription >& description);
  static void
  ReadOpacityIndexingParticleInput(CBuildContext& ctx, CInputStream& in,
                                   rstl::single_ptr< COpacityIndexingDescription >& description);
  static CAABox* ReadSleepBoundsParticleInput(CBuildContext& ctx, CInputStream& in);
  static rstl::single_ptr< CParticleSystemAudioEventsDescription >
  ReadAudioEventsParticleInput(CBuildContext& ctx, CInputStream& in);

  static rstl::optional_object< CToken > GetToken(CBuildContext& ctx, CInputStream& in, uint type);
  static CToken* GetTextureToken(CBuildContext& ctx, CInputStream& in);
  static rstl::optional_object< CToken > GetModelToken(CBuildContext& ctx, CInputStream& in);
  static rstl::optional_object< CToken > GetVectorFieldToken(CBuildContext& ctx, CInputStream& in);
  static rstl::optional_object< TToken< CGenDescription > >
  GetChildGeneratorDesc(CBuildContext& ctx, CInputStream& in);
  static rstl::optional_object< TToken< CSwooshDescription > >
  GetSwooshGeneratorDesc(CBuildContext& ctx, CInputStream& in);
  static rstl::optional_object< TToken< CAudioSoundEffect > >
  GetSoundEffectToken(CBuildContext& ctx, CInputStream& in);

  // Where a variable of it belongs.
  static NEvaluator::EVarContext
  GetStorageGranularityForInputGranularity(IElement* element, NEvaluator::EVarContext usual);
  static NEvaluator::EVarContext GetIntensityVariableSpace(CElementTypeReal& intensity);
  static NEvaluator::EVarContext GetAlphaArrayTextureSliceVariableSpace(CElementTypeTexture& texture);
  static int ConvertWaterSortMode(NParticle::EWaterSortMode mode);

  // Make a variable of an element and read that instead.
  static void ModifyIntElementForStorage(CElementTypeInt& element, CBuildContext& ctx,
                                         NEvaluator::EVarContext context, ushort component);
  static void ModifyRealElementForStorage(CElementTypeReal& element, CBuildContext& ctx,
                                          NEvaluator::EVarContext context, ushort component);
  static void ModifyVectorElementForStorage(CElementTypeVector& element, CBuildContext& ctx,
                                            NEvaluator::EVarContext context, ushort component);
  static void ModifyColorElementForStorage(CElementTypeColor& element, CBuildContext& ctx,
                                           NEvaluator::EVarContext context, ushort component);
  static void ModifyRotationElementForStorage(CElementTypeRotation& element, CBuildContext& ctx,
                                              NEvaluator::EVarContext context, ushort component);
  static IElement* GetModifiedElementForStorage(IElement* element, CBuildContext& ctx,
                                                NEvaluator::EVarContext context, ushort component);
  static bool ModifyElementForStorage(IElement** element, bool& modified, CBuildContext& ctx,
                                      NEvaluator::EVarContext context, ushort component);
  // Makes the variable for it.
  static void SetUpShuffledIndexing(CBuildContext& ctx, int count, CIndexShuffler& shuffler);
};
