#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CComplexElement.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CIntElement.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleEventKeyframeData.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/CRealElement.hpp"
#include "Kyoto/Particles/CSpawnSystemComponentDescription.hpp"
#include "Kyoto/Particles/CSpawnSystemKeyframeData.hpp"
#include "Kyoto/Particles/CUVElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

using namespace NParticleDataFactoryUtils;

// CParticleDataFactory: the parts of an effect.

// The game has all of these inline here.
static inline NEvaluator::SAddVarAddress AddSystemVar(CBuildContext& ctx,
                                                      NEvaluator::EValueType type, int id,
                                                      IElement* value) {
  return ctx.SystemVarBuilder()->AddDefinedVar(NEvaluator::kVC_System, type, id, value);
}
static inline NEvaluator::SAddVarAddress AddNodeVar(CBuildContext& ctx, NEvaluator::EValueType type,
                                                    int id, IElement* value) {
  return ctx.NodeVarBuilder()->AddDefinedVar(NEvaluator::kVC_Particle, type, id, value);
}

static inline void ReadInputHeader(CBuildContext& ctx, CInputStream& in) {
  switch (in.ReadUint8()) {
  case 0:
  case 4:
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
  case 5:
    ctx.mVarContext = NEvaluator::kVC_SubParticle;
    break;
  }
}

// The light gets it, if there is one.
template < typename E >
static inline void SetLightInput(CGenDescription* desc, E CParticleLightDescription::*input,
                                 const E& element) {
  if (desc->mLight.get() != nullptr) {
    desc->mLight.get()->*input = element;
  } else {
    delete element.get();
  }
}

// Null for one that is over from the start.
static inline CElementTypeInt ReadParticleLifetime(CBuildContext& ctx, CInputStream& in) {
  const int kLongest = 0x1000000;
  const CElementTypeInt element = ReadIntElement(ctx, in);
  int value;
  if (element->IsConstant(nullptr) && element->GetConstValue(value)) {
    if (value <= 0) {
      delete element.get();
      return CElementTypeInt(nullptr);
    }
    if (value <= kLongest) {
      return element;
    }
    delete element.get();
    return CElementTypeInt(new ("NA", nullptr) CIEConstant(kLongest));
  }
  return CElementTypeInt(new ("NA", nullptr) CIEClampConstant(element, 1, kLongest));
}

static inline NEvaluator::EVarContext GetAlphaSliceSpace(CElementTypeTexture& texture) {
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

static inline int ConvertWaterSort(uchar mode) {
  switch (mode) {
  case NParticle::kWSM_Unknown1:
    return 5;
  case NParticle::kWSM_Unknown2:
    return 1;
  default:
    return 0;
  }
}

// What an effect that isn't as it should be says; nothing prints it.
static inline void Warn(const rstl::string&) {}

bool CParticleDataFactory::CreateGPSM(CBuildContext& ctx, CInputStream& in, CGenDescription* desc,
                                      const CObjectId& id) {
  CObjectId materialInstance = CObjectId::Invalid();
  for (;;) {
    const uint input = in.ReadUint32();
    ReadInputHeader(ctx, in);
    switch (input) {
    case 'ADV1':
      AddNodeVar(ctx, NEvaluator::kVT_Real, 0, GetRealElement(ctx, in).get());
      break;
    case 'ADV2':
      AddNodeVar(ctx, NEvaluator::kVT_Real, 1, GetRealElement(ctx, in).get());
      break;
    case 'ADV3':
      AddNodeVar(ctx, NEvaluator::kVT_Real, 2, GetRealElement(ctx, in).get());
      break;
    case 'ADV4':
      AddNodeVar(ctx, NEvaluator::kVT_Real, 3, GetRealElement(ctx, in).get());
      break;
    case 'ADV5':
      AddNodeVar(ctx, NEvaluator::kVT_Real, 4, GetRealElement(ctx, in).get());
      break;
    case 'ADV6':
      AddNodeVar(ctx, NEvaluator::kVT_Real, 5, GetRealElement(ctx, in).get());
      break;
    case 'ADV7':
      AddNodeVar(ctx, NEvaluator::kVT_Real, 6, GetRealElement(ctx, in).get());
      break;
    case 'ADV8':
      AddNodeVar(ctx, NEvaluator::kVT_Real, 7, GetRealElement(ctx, in).get());
      break;
    case 'ADV9':
      AddNodeVar(ctx, NEvaluator::kVT_Real, 8, GetRealElement(ctx, in).get());
      break;
    case 'AERO': {
      IElement* const element = GetRealElement(ctx, in).get();
      const NEvaluator::EVarContext context =
          element->IsConstantAfterStart(nullptr) ? NEvaluator::kVC_System : NEvaluator::kVC_Particle;
      desc->mParticle.mRender.mOpacityErosionVar = AddDefinedVar(ctx, context, NEvaluator::kVT_Real, 0x12, element);
      break;
    }
    case 'ALSC':
      GetIntElementAsConst(rstl::string_l("ParticleAlphaSourceChannel"), ctx, in, -1);
      break;
    case 'ANTH':
      ReadAnimatedThresholdingParticleInput(ctx, in, desc->mParticle.mRender.mAnimatedThresholding);
      break;
    case 'AUDE':
      desc->SetAudioEventsDescription(ReadAudioEventsParticleInput(ctx, in));
      break;
    case 'BLIT':
      desc->mSystem.xc0_3_ = GetBool(in);
      break;
    case 'CAV0':
      AddNodeVar(ctx, NEvaluator::kVT_Color, 0, GetColorElement(ctx, in, NEvaluator::kVC_Particle).get());
      break;
    case 'CAV1':
      AddNodeVar(ctx, NEvaluator::kVT_Color, 1, GetColorElement(ctx, in, NEvaluator::kVC_Particle).get());
      break;
    case 'CAV2':
      AddNodeVar(ctx, NEvaluator::kVT_Color, 2, GetColorElement(ctx, in, NEvaluator::kVC_Particle).get());
      break;
    case 'CAV3':
      AddNodeVar(ctx, NEvaluator::kVT_Color, 3, GetColorElement(ctx, in, NEvaluator::kVC_Particle).get());
      break;
    case 'CIND':
      desc->mParticle.mRender.xa0_0_ = GetBool(in);
      break;
    case 'CLRI':
      ReadColorIndexingParticleInput(ctx, in, desc->mParticle.mRender.mColorIndexing);
      break;
    case 'CLTX':
    case 'DDIT':
      GetBool(in);
      break;
    case 'COLR':
      desc->mParticle.mColor = GetColorElement(ctx, in, NEvaluator::kVC_Particle);
      desc->mParticle.x1c_8_ = desc->mParticle.mColor->IsConstant(nullptr);
      break;
    case 'CSSD':
      desc->mChildSystems.x58_ =
          AddSystemVar(ctx, NEvaluator::kVT_Int, 0x16, ReadIntElement(ctx, in).get());
      break;
    case 'DBIS':
      desc->mUpdateTimeOffset = ReadRealAsConst(rstl::string_l("DepthBias"), ctx, in, 0.0f);
      break;
    case 'DBPS':
      desc->mSystem.xc0_4_ = GetBool(in);
      break;
    case 'DBSO':
      desc->x6b_2_ = GetBool(in);
      break;
    case 'DEFX':
      desc->mFogMode = GetBool(in);
      break;
    case 'DFLG':
      desc->x548_ = GetCustomElement(in);
      break;
    case 'DFOG':
      desc->mFogSet = GetBool(in);
      break;
    case 'DPRE':
      desc->mRenderInDepthPass = in.ReadBool();
      break;
    case 'DVVN':
      desc->x6a_ = in.ReadUint8();
      desc->mParticle.mRender.mIsInverseExposed = desc->GetDefaultInverseExposure();
      break;
    case 'EMTE':
      desc->mEmitter.x20_ = GetBoolElement(ctx, in);
      break;
    case 'EMTR': {
      bool isCodeControlled;
      desc->mEmitter.mEmitter = GetEmitterElement(ctx, in, isCodeControlled);
      desc->mEmitter.mIsCodeControlled = isCodeControlled;
      break;
    }
    case 'EMTU':
      desc->mParticle.mTransformed.x58_3_ = GetBool(in);
      break;
    case 'EMVR':
      desc->mEmitterMover = GetMoverElement(ctx, in, NEvaluator::kVC_System, 0xffff);
      break;
    case 'FRMD':
      desc->mSystem.mFaceReflectMode = uchar(in.ReadUint32());
      break;
    case 'FXBI':
      desc->mSystem.xc0_12_ = GetBool(in);
      desc->mSystem.xc0_13_ = true;
      break;
    case 'FXBM':
      desc->mSystem.x60_ = GetVectorElement(ctx, in);
      break;
    case 'FXBO':
      desc->mSystem.x58_ = GetVectorElement(ctx, in);
      break;
    case 'FXBR':
      desc->mSystem.x50_ = GetRealElement(ctx, in);
      break;
    case 'FXBT':
      desc->mSystem.xc0_11_ = GetBool(in);
      break;
    case 'GRTE':
      desc->mEmitter.mRate = GetRealElement(ctx, in);
      break;
    case 'IAV0':
      AddNodeVar(ctx, NEvaluator::kVT_Int, 0, ReadIntElement(ctx, in).get());
      break;
    case 'IAV1':
      AddNodeVar(ctx, NEvaluator::kVT_Int, 1, ReadIntElement(ctx, in).get());
      break;
    case 'IAV2':
      AddNodeVar(ctx, NEvaluator::kVT_Int, 2, ReadIntElement(ctx, in).get());
      break;
    case 'IAV3':
      AddNodeVar(ctx, NEvaluator::kVT_Int, 3, ReadIntElement(ctx, in).get());
      break;
    case 'ICTS':
      ctx.x12c_ = CObjectId(in);
      break;
    case 'IDTS':
      ctx.x13c_ = CObjectId(in);
      break;
    case 'IEVM': {
      const float fastest = ReadRealAsConst(
          rstl::string_l("Inherited Emitter Velocity Max Magnitude"), ctx, in, 0.0f);
      if (fastest > 0.0f) {
        desc->mEmitter.x38_ = AddSystemVar(ctx, NEvaluator::kVT_Real, 0x18,
                                           new ("NA", nullptr) CREConstant(fastest));
      }
      break;
    }
    case 'IEXP':
      desc->mParticle.mRender.mIsInverseExposed = in.ReadBool();
      break;
    case 'IITS':
      ctx.x14c_ = CObjectId(in);
      break;
    case 'INDM':
      desc->mParticle.mRender.xa0_1_ = GetBool(in);
      break;
    case 'INDP':
      desc->mParticle.mRender.xa0_2_ = GetBool(in);
      break;
    case 'INTP':
      desc->mGlobalOffset = GetVectorElement(ctx, in);
      break;
    case 'INTR':
      desc->mGlobalRotation = GetRotationElement(ctx, in);
      break;
    case 'INTS':
      desc->mGlobalScale = GetVectorElement(ctx, in);
      break;
    case 'INTT':
      desc->mGlobalTranslation = GetVectorElement(ctx, in);
      break;
    case 'ISDT':
      desc->mShutDownInstantly = in.ReadBool();
      break;
    case 'ISTR':
      desc->mParticle.mRender.x98_ = GetRealElement(ctx, in);
      break;
    case 'ISVF':
      desc->mEmitter.mInheritedVelocity = GetRealElement(ctx, in);
      break;
    case 'ITEN': {
      IElement* const element = GetRealElement(ctx, in).get();
      const NEvaluator::EVarContext context =
          element->IsConstant(nullptr) ? NEvaluator::kVC_System : NEvaluator::kVC_Particle;
      desc->mParticle.x38_ = AddDefinedVar(ctx, context, NEvaluator::kVT_Real, 0x10, element);
      break;
    }
    case 'ITPE':
      desc->mEmitter.x4a_3_ = GetBool(in);
      break;
    case 'IVSE':
      desc->mEmitter.x4a_2_ = GetBool(in);
      break;
    case 'KILL':
      desc->mSystem.mEndsSystem = GetBoolElement(ctx, in);
      break;
    case 'KPAL':
      desc->mSystem.xc0_6_ = in.ReadBool();
      break;
    case 'KSSM': {
      if (in.ReadUint32() != 'CNST') {
        break;
      }
      const uint version = in.ReadUint32();
      const NParticle::EKeyframeDataType type = NParticle::EKeyframeDataType(in.ReadUint32());
      const int endFrame = in.ReadInt32();
      CGenDescription::SChildSystems& children = desc->mChildSystems;
      const int components = in.ReadInt32();
      children.mComponents.reserve(components);
      ctx.ComponentVarBuildersReserveBack(components);
      for (int i = 0; i < components; ++i) {
        children.mComponents.push_back(NEW CSpawnSystemComponentDescription(ctx, in));
      }
      const int keyframes = in.ReadInt32();
      children.mKeyframes.reserve(keyframes);
      for (int i = 0; i < keyframes; ++i) {
        children.mKeyframes.push_back(
            NEW CSpawnSystemKeyframeData(version, type, endFrame, ctx, in, children.mComponents));
      }
      break;
    }
    case 'LCAM':
      delete ReadColorElement(ctx, in).get();
      break;
    case 'LCLR':
      SetLightInput(desc, &CParticleLightDescription::mColor, ReadColorElement(ctx, in));
      break;
    case 'LFOT': {
      const uchar falloff = in.ReadUint8();
      if (desc->mLight.get() != nullptr) {
        desc->mLight->SetAttenuationType(CParticleLightDescription::DetermineAttenuationType(
            NParticle::ELightFalloff(falloff)));
      }
      break;
    }
    case 'LIAN':
      SetLightInput(desc, &CParticleLightDescription::mInnerAngle, GetRealElement(ctx, in));
      break;
    case 'LINT':
      SetLightInput(desc, &CParticleLightDescription::mIntensity, GetRealElement(ctx, in));
      break;
    case 'LIRD':
      SetLightInput(desc, &CParticleLightDescription::mRadius, GetRealElement(ctx, in));
      break;
    case 'LIT_':
      desc->mSystem.mIsLitByDynamicLighting = GetBool(in);
      break;
    case 'LIXP': {
      const bool apply = in.ReadBool();
      if (desc->mLight.get() != nullptr) {
        desc->mLight->SetApplyInverseExposure(apply);
      }
      break;
    }
    case 'LMRO':
    case 'VISI':
      in.ReadUint8();
      break;
    case 'LOAN':
      SetLightInput(desc, &CParticleLightDescription::mOuterAngle, GetRealElement(ctx, in));
      break;
    case 'LORD':
      SetLightInput(desc, &CParticleLightDescription::mFalloffStart, GetRealElement(ctx, in));
      break;
    case 'LSNM':
      ReadName(in);
      break;
    case 'LSPS':
      SetLightInput(desc, &CParticleLightDescription::mFraction, GetRealElement(ctx, in));
      break;
    case 'LTM2':
      desc->mParticle.mLifetime = ReadParticleLifetime(ctx, in);
      break;
    case 'LTME':
      desc->mParticle.x1c_1_ = true;
      desc->mParticle.mLifetime = ReadParticleLifetime(ctx, in);
      break;
    case 'LTYP': {
      const uchar type = in.ReadUint8();
      if (desc->mLight.get() != nullptr) {
        desc->mLight->SetLightType(
            CParticleLightDescription::DetermineLightType(NParticle::ELightType(type)));
      }
      break;
    }
    case 'MAXP':
      desc->mEmitter.mMaxParticles = ReadIntElement(ctx, in);
      break;
    case 'MBLR':
      desc->mParticle.mSprite.x34_2_ = in.ReadBool();
      break;
    case 'MBSP':
      desc->mParticle.mSprite.x35_ = in.ReadUint8();
      break;
    case 'MTIN':
      in.ReadUint8();
      materialInstance = CObjectId(in);
      break;
    case 'NCSY':
      desc->mChildSystems.x50_ = ReadIntElement(ctx, in);
      break;
    case 'NDSY':
      desc->mChildSystems.x68_ = ReadIntElement(ctx, in);
      break;
    case 'NTIK':
      desc->mSystem.xc0_14_ = GetBool(in);
      break;
    case 'ONET':
      desc->mParticle.x1c_0_ = GetBool(in);
      break;
    case 'OPCI':
      ReadOpacityIndexingParticleInput(ctx, in, desc->mParticle.mRender.mOpacityIndexing);
      break;
    case 'OPTS':
      desc->mSystem.xc0_5_ = in.ReadBool();
      break;
    case 'ORNT':
      desc->mParticle.mSprite.x3d_ = GetIntElementAsConst(
          rstl::string_l("ParticleVelocityOrientationMode"), ctx, in, 0);
      if (desc->mParticle.mSprite.x3d_ == 1) {
        CElementTypeVector none(nullptr);
        desc->mParticle.mSprite.x30_ =
            ctx.mAddresses[1].mHasId
                ? ctx.mAddresses[1]
                : AddNodeVar(ctx, NEvaluator::kVT_Vector, 0x32, none.get());
      }
      break;
    case 'ORTC':
      desc->mParticle.mTransformed.x58_4_ = GetBool(in);
      break;
    case 'OSDM':
      desc->mPassOnShutdownMode = in.ReadBool();
      break;
    case 'OVEC': {
      const CElementTypeVector orientation = GetVectorElement(ctx, in);
      const NEvaluator::EVarContext context =
          orientation->IsConstant(nullptr) ? NEvaluator::kVC_System : NEvaluator::kVC_Particle;
      if (ctx.mAddresses[1].mHasId) {
        desc->mParticle.mSprite.x30_ = ctx.mAddresses[1];
        delete orientation.get();
      } else {
        desc->mParticle.mSprite.x30_ =
            AddDefinedVar(ctx, context, NEvaluator::kVT_Vector, 0x32, orientation.get());
      }
      break;
    }
    case 'PBDM':
      desc->mParticle.mRender.mBlendMode = NParticle::EBlendMode(
          GetIntElementAsConst(rstl::string_l("ParticleBlendMode"), ctx, in, 0));
      break;
    case 'PISY':
      desc->mChildSystems.x78_ =
          AddSystemVar(ctx, NEvaluator::kVT_Int, 0x17, ReadIntElement(ctx, in).get());
      break;
    case 'PMCF':
      desc->mParticle.mTransformed.x58_5_ = GetBool(in);
      break;
    case 'PMDL':
      desc->mParticle.mModel.mModel = GetModelElement(ctx, in);
      break;
    case 'PMLT':
    case 'PMOO':
    case 'PMUS':
    case 'RDOP':
    case 'SCNV':
      GetBool(in);
      break;
    case 'PMOP':
      desc->mParticle.mTransformed.x18_ = GetVectorElement(ctx, in);
      break;
    case 'PMOV':
      desc->mParticle.mTransformed.x38_ = GetVectorElement(ctx, in);
      break;
    case 'PMPH':
      desc->mParticle.mModel.mLifetimeVar =
          AddNodeVar(ctx, NEvaluator::kVT_Real, 0xa, GetRealElement(ctx, in).get());
      break;
    case 'PMPV':
      desc->mParticle.mTransformed.x40_ = GetVectorElement(ctx, in);
      break;
    case 'PMRB':
      desc->mParticle.mTransformed.x58_0_ = GetBool(in);
      break;
    case 'PMRQ':
      desc->mParticle.mTransformed.mRotation = GetRotationElement(ctx, in);
      break;
    case 'PMRT':
      desc->mParticle.mTransformed.mEulerRotation = GetVectorElement(ctx, in);
      break;
    case 'PMSC':
      desc->mParticle.mTransformed.x30_ = GetVectorElement(ctx, in);
      break;
    case 'PMTR':
      in.ReadUint8();
      desc->mParticle.mRender.mParticleCustomMaterialData.reset(
          NEW CCustomMaterialDataDescription(NEvaluator::kVC_Particle, ctx, in));
      break;
    case 'PSLT':
      desc->mSystem.mLifetime = ReadIntElement(ctx, in);
      break;
    case 'PSMX':
      desc->mChildSystems.x40_ = ReadIntElement(ctx, in);
      break;
    case 'PSPS':
      ctx.x118_ = CObjectId(in);
      ctx.x128_ = in.ReadInt32();
      break;
    case 'PSTP':
      GetIntElementAsConst(rstl::string_l("ShaderType"), ctx, in, -1);
      break;
    case 'PSTS':
      desc->mSystem.mTimeScale = GetRealElement(ctx, in);
      break;
    case 'PSWT':
      desc->mSystem.mWarmupTicks =
          GetIntElementAsConst(rstl::string_l("WarmupTime"), ctx, in, 0);
      break;
    case 'PVAR':
      desc->mVariables.reset(NEW CParticleVariablesDescription(ctx, in));
      ctx.mVariables = desc->mVariables.get();
      break;
    case 'PVRS':
      desc->mParticle.mRender.xa4_ = GetIntElementAsConst(rstl::string_l("ShadingRate"), ctx, in, 0);
      break;
    case 'PWGT':
    case 'XTAD':
      delete GetRealElement(ctx, in).get();
      break;
    case 'RAV0':
      AddNodeVar(ctx, NEvaluator::kVT_Rotation, 0, GetRotationElement(ctx, in).get());
      break;
    case 'RAV1':
      AddNodeVar(ctx, NEvaluator::kVT_Rotation, 1, GetRotationElement(ctx, in).get());
      break;
    case 'ROTA':
      desc->mParticle.mSprite.mRotation = SetupRotation(ctx, in);
      break;
    case 'RSV0':
    case 'RSV1':
    case 'RSV2':
    case 'RSV3':
    case 'RSV4':
    case 'RSV5':
    case 'RSV6':
    case 'RSV7':
    case 'RSV8':
    case 'RSV9':
      AddSystemVar(ctx, NEvaluator::kVT_Rotation, input - 'RSV0', GetRotationElement(ctx, in).get());
      break;
    case 'SAXS':
      desc->mSystem.x70_ =
          AddSystemVar(ctx, NEvaluator::kVT_Vector, 0x2d, GetVectorElement(ctx, in).get());
      break;
    case 'SBIS':
      desc->mSortBias = ReadRealAsConst(rstl::string_l("SortBias"), ctx, in, 0.0f);
      break;
    case 'SCTR':
      desc->mParticle.mSprite.SetCenterFromInt(
          GetIntElementAsConst(rstl::string_l("SpriteCenter"), ctx, in, 0));
      break;
    case 'SCX0':
      if (GetComplexElement(ctx, in).get() == nullptr) {
        return false;
      }
      break;
    case 'SEED':
      desc->mSystem.mSeed = ReadIntElement(ctx, in);
      break;
    case 'SELC':
      ctx.x16c_ = CObjectId(in);
      break;
    case 'SEPO':
    case 'SSPO':
      delete GetVectorElement(ctx, in).get();
      break;
    case 'SESD':
      desc->mChildSystems.x98_ =
          AddSystemVar(ctx, NEvaluator::kVT_Int, 0x1a, ReadIntElement(ctx, in).get());
      break;
    case 'SFTD':
      desc->mParticle.mRender.x94_ =
          AddSystemVar(ctx, NEvaluator::kVT_Real, 0x11, GetRealElement(ctx, in).get());
      break;
    case 'SHTM':
      desc->mShutdownMode = NParticle::EShutdownMode(in.ReadUint8());
      break;
    case 'SHTT':
      desc->mShutdownTime =
          AddSystemVar(ctx, NEvaluator::kVT_Int, 0xa, ReadIntElement(ctx, in).get());
      break;
    case 'SISY':
      desc->mChildSystems.x7c_ =
          AddSystemVar(ctx, NEvaluator::kVT_Int, 0x18, ReadIntElement(ctx, in).get());
      break;
    case 'SIZE':
      desc->mParticle.mSprite.mSize = GetRealElement(ctx, in);
      break;
    case 'SLBD':
      in.ReadUint32();
      desc->mParticle.mRender.mSleepBounds.reset(NEW CAABox(in));
      break;
    case 'SLDS': {
      const float distance = ReadRealAsConst(rstl::string_l("SleepDistance"), ctx, in, 0.0f);
      desc->mParticle.mRender.mSleepDistanceSq = distance * distance;
      break;
    }
    case 'SMTR':
      in.ReadUint8();
      desc->mParticle.mRender.mSystemCustomMaterialData.reset(
          NEW CCustomMaterialDataDescription(NEvaluator::kVC_System, ctx, in));
      break;
    case 'SMVR':
      desc->mSystemMover = GetMoverElement(ctx, in, NEvaluator::kVC_System, 0xffff);
      break;
    case 'SORT':
      desc->mSystem.mSortMode = in.ReadUint32();
      break;
    case 'SPCL':
      desc->mChildSystems.mColor = ReadColorElement(ctx, in);
      break;
    case 'SPWR':
      desc->mChildSystems.mRotation = GetRotationElement(ctx, in);
      break;
    case 'SPWS':
      desc->mChildSystems.mScale = GetVectorElement(ctx, in);
      break;
    case 'SPWT':
      desc->mChildSystems.mTranslation = GetVectorElement(ctx, in);
      break;
    case 'SSHP':
      desc->mParticle.mSprite.x3c_ = in.ReadUint8();
      break;
    case 'SSSD':
      desc->mChildSystems.x88_ =
          AddSystemVar(ctx, NEvaluator::kVT_Int, 0x19, ReadIntElement(ctx, in).get());
      break;
    case 'SSWH':
      ctx.x15c_ = CObjectId(in);
      break;
    case 'SSWT':
      desc->mSystem.xc8_ =
          GetIntElementAsConst(rstl::string_l("SoftWarmupTime"), ctx, in, 0);
      break;
    case 'SSZE':
      desc->mParticle.mSprite.x28_ = GetRealElement(ctx, in);
      break;
    case 'STRY':
      desc->x6b_6_ = in.ReadBool();
      break;
    case 'SVC0':
    case 'SVC1':
    case 'SVC2':
    case 'SVC3':
    case 'SVC4':
    case 'SVC5':
    case 'SVC6':
    case 'SVC7':
    case 'SVC8':
    case 'SVC9':
      AddSystemVar(ctx, NEvaluator::kVT_Color, input - 'SVC0', GetColorElement(ctx, in, NEvaluator::kVC_System).get());
      break;
    case 'SVI0':
    case 'SVI1':
    case 'SVI2':
    case 'SVI3':
    case 'SVI4':
    case 'SVI5':
    case 'SVI6':
    case 'SVI7':
    case 'SVI8':
    case 'SVI9':
      AddSystemVar(ctx, NEvaluator::kVT_Int, input - 'SVI0', ReadIntElement(ctx, in).get());
      break;
    case 'SVR0':
    case 'SVR1':
    case 'SVR2':
    case 'SVR3':
    case 'SVR4':
    case 'SVR5':
    case 'SVR6':
    case 'SVR7':
    case 'SVR8':
    case 'SVR9':
      AddSystemVar(ctx, NEvaluator::kVT_Real, input - 'SVR0', GetRealElement(ctx, in).get());
      break;
    case 'SVV0':
    case 'SVV1':
    case 'SVV2':
    case 'SVV3':
    case 'SVV4':
    case 'SVV5':
    case 'SVV6':
    case 'SVV7':
    case 'SVV8':
    case 'SVV9':
      AddSystemVar(ctx, NEvaluator::kVT_Vector, input - 'SVV0', GetVectorElement(ctx, in).get());
      break;
    case 'SYSR':
      desc->mSystemRotation = GetRotationElement(ctx, in);
      break;
    case 'SYSS':
      desc->mSystemScale = GetVectorElement(ctx, in);
      break;
    case 'SYST':
      desc->mSystemTranslation = GetVectorElement(ctx, in);
      break;
    case 'TEMR':
      desc->mEmitterRotation = GetRotationElement(ctx, in);
      break;
    case 'TEMT':
      desc->mEmitterTranslation = GetVectorElement(ctx, in);
      break;
    case 'TEXA': {
      bool hasTransform;
      desc->mParticle.mRender.mAlpha = GetTextureElement(ctx, in, hasTransform);
      if (IElement::IsArrayTextureEvaluator(desc->mParticle.mRender.mAlpha.get())) {
        const NEvaluator::EVarContext context = GetAlphaSliceSpace(desc->mParticle.mRender.mAlpha);
        desc->mParticle.mRender.mAlphaSliceVar = AddDefinedVar(
            ctx, context, NEvaluator::kVT_Texture, 0xc, desc->mParticle.mRender.mAlpha.get());
        desc->mParticle.mRender.mOwnsAlpha = false;
      }
      if (hasTransform) {
        int wrapMode;
        desc->mParticle.mRender.mAlphaTransform =
            GetTextureTransformElement(ctx, in, NEvaluator::kVC_Particle, wrapMode);
        if (desc->mParticle.mRender.mAlpha.get() == nullptr) {
          delete desc->mParticle.mRender.mAlphaTransform.get();
          desc->mParticle.mRender.mAlphaTransform = CElementTypeTextureTransform(nullptr);
        } else if (desc->mParticle.mRender.mAlphaTransform.get() != nullptr) {
          desc->mParticle.mRender.mAlphaWrapMode = wrapMode;
        }
      }
      break;
    }
    case 'TEXR': {
      bool hasTransform;
      desc->mParticle.mRender.mDiffuse = GetTextureElement(ctx, in, hasTransform);
      if (hasTransform) {
        int wrapMode;
        desc->mParticle.mRender.mDiffuseTransform =
            GetTextureTransformElement(ctx, in, NEvaluator::kVC_Particle, wrapMode);
        if (desc->mParticle.mRender.mDiffuse.get() == nullptr &&
            desc->mParticle.mRender.mDiffuseTransform.get() != nullptr &&
            desc->mParticle.mPrimitiveType != NParticle::EPrimitiveType(3)) {
          delete desc->mParticle.mRender.mDiffuseTransform.get();
          desc->mParticle.mRender.mDiffuseTransform = CElementTypeTextureTransform(nullptr);
          Warn(rstl::string_l("Particle system specified texture transform, but no texture. Texture transform deleted!"));
        }
        if (desc->mParticle.mRender.mDiffuseTransform.get() != nullptr) {
          desc->mParticle.mRender.mDiffuseWrapMode = wrapMode;
        }
      }
      break;
    }
    case 'TIND': {
      bool hasTransform;
      desc->mParticle.mRender.mIndirect = GetTextureElement(ctx, in, hasTransform);
      if (hasTransform) {
        int wrapMode;
        const CElementTypeTextureTransform transform =
            GetTextureTransformElement(ctx, in, NEvaluator::kVC_Particle, wrapMode);
        if (transform.get() != nullptr) {
          delete transform.get();
          Warn(rstl::string_l("Texture transform not supported for indirect texture on generic particle system!"));
        }
      }
      break;
    }
    case 'TMTR':
      in.ReadUint8();
      desc->mParticle.mRender.mTextureTransforms.reset(
          NEW CTextureTransformCustomMaterialDataDescription(NEvaluator::kVC_Particle, ctx, in));
      break;
    case 'TNML':
    case 'TSPH':
      delete GetTextureToken(ctx, in);
      break;
    case 'UDLS':
      desc->x6b_4_ = GetBool(in);
      break;
    case 'UGFP':
      desc->x6b_1_ = GetBool(in);
      break;
    case 'VAV1':
      AddNodeVar(ctx, NEvaluator::kVT_Vector, 0, GetVectorElement(ctx, in).get());
      break;
    case 'VAV2':
      AddNodeVar(ctx, NEvaluator::kVT_Vector, 1, GetVectorElement(ctx, in).get());
      break;
    case 'VAV3':
      AddNodeVar(ctx, NEvaluator::kVT_Vector, 2, GetVectorElement(ctx, in).get());
      break;
    case 'VAV4':
      AddNodeVar(ctx, NEvaluator::kVT_Vector, 3, GetVectorElement(ctx, in).get());
      break;
    case 'VEBS':
      desc->mSystem.mVisorEffect.mBloomScale = GetRealElement(ctx, in);
      break;
    case 'VEDT':
      desc->mSystem.mVisorEffect.mDuration = GetIntElementAsConst(
          rstl::string_l("VisorEffectOverrideTimeTicks"), ctx, in, CParticleValues::skVisorEffectOverrideTimeTicks);
      break;
    case 'VEL1':
      desc->mParticle.mVelocityMods.mModifiers[0] = GetModVectorElement(ctx, in).get();
      break;
    case 'VEL2':
      desc->mParticle.mVelocityMods.mModifiers[1] = GetModVectorElement(ctx, in).get();
      break;
    case 'VEL3':
      desc->mParticle.mVelocityMods.mModifiers[2] = GetModVectorElement(ctx, in).get();
      break;
    case 'VEL4':
      desc->mParticle.mVelocityMods.mModifiers[3] = GetModVectorElement(ctx, in).get();
      break;
    case 'VEMC':
      desc->mSystem.mVisorEffect.mInnerTint = GetColorElement(ctx, in, NEvaluator::kVC_System);
      break;
    case 'VESC':
      desc->mSystem.mVisorEffect.mOuterTint = GetColorElement(ctx, in, NEvaluator::kVC_System);
      break;
    case 'VESM':
      desc->mSystem.mVisorEffect.mSplatSize2 = ReadRealAsConst(rstl::string_l("VisorEffectParticleMaxScale"), ctx, in, CParticleValues::skVisorEffectParticleMaxScale);
      break;
    case 'VESN':
      desc->mSystem.mVisorEffect.mSplatSize1 = ReadRealAsConst(rstl::string_l("VisorEffectParticleMinScale"), ctx, in, CParticleValues::skVisorEffectParticleMinScale);
      break;
    case 'VETC':
      desc->mSystem.mVisorEffect.mTint = GetColorElement(ctx, in, NEvaluator::kVC_System);
      break;
    case 'VGD1':
      if (GetBool(in)) {
        desc->mParticle.mVelocityMods.mSpaces[0] = 2;
      }
      break;
    case 'VGD2':
      if (GetBool(in)) {
        desc->mParticle.mVelocityMods.mSpaces[1] = 2;
      }
      break;
    case 'VGD3':
      if (GetBool(in)) {
        desc->mParticle.mVelocityMods.mSpaces[2] = 2;
      }
      break;
    case 'VGD4':
      if (GetBool(in)) {
        desc->mParticle.mVelocityMods.mSpaces[3] = 2;
      }
      break;
    case 'VISD': {
      const CVector3f size = ReadVectorAsConst(rstl::string_l("VisibilityQueryDimensions"), ctx, in,
                                               CVector3f::skOneVector);
      desc->mVisibilityQueryDesc[0] = size.GetX();
      desc->mVisibilityQueryDesc[1] = size.GetY();
      break;
    }
    case 'VMD1':
      if (GetBool(in)) {
        desc->mParticle.mVelocityMods.mSpaces[0] = 1;
      }
      break;
    case 'VMD2':
      if (GetBool(in)) {
        desc->mParticle.mVelocityMods.mSpaces[1] = 1;
      }
      break;
    case 'VMD3':
      if (GetBool(in)) {
        desc->mParticle.mVelocityMods.mSpaces[2] = 1;
      }
      break;
    case 'VMD4':
      if (GetBool(in)) {
        desc->mParticle.mVelocityMods.mSpaces[3] = 1;
      }
      break;
    case 'VMPC':
      desc->mParticle.mVelocityMods.x48_1_ = GetBool(in);
      break;
    case 'VSPC':
      desc->mEmitter.x48_ =
          GetIntElementAsConst(rstl::string_l("EmitterVelocitySpace"), ctx, in, 0);
      break;
    case 'WSTP':
      desc->mWaterSortMode =
          ConvertWaterSort(GetIntElementAsConst(rstl::string_l("WaterSortType"), ctx, in, -1));
      break;
    case 'XFMD':
      desc->mTransformMode = NParticle::ETransformMode(
          GetIntElementAsConst(rstl::string_l("TransformMode"), ctx, in, NParticle::kTM_EmitterOnly));
      break;
    case 'ZBUF':
      desc->mSystem.xc0_0_ = GetBool(in);
      break;
    case 'ZTES':
      desc->mSystem.xc0_1_ = GetBool(in);
      break;
    case '_END':
      desc->mParticle.mModel.SetupModels(ctx);
      desc->Compile(ctx);
      desc->InitRenderState(ctx, id, materialInstance);
      return true;
    default:
      return false;
    }
  }
}
