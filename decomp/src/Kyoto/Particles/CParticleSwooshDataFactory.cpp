#include "Kyoto/Particles/CParticleSwooshDataFactory.hpp"

#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CIntElement.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleEventKeyframeData.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/CRotationElement.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/CVectorElement.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/algorithm.hpp"

using namespace NParticleDataFactoryUtils;

const CFactoryFnReturn CParticleSwooshDataFactory::ParticleSwooshDataFactory(
    const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size, IObjectStore* store) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CBuildContext ctx(tag, in, store, CBuildContext::kLC_Unknown0);
  CSwooshDescription* const desc = LoadGeneratorDesc(ctx, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CSwooshDescription >(desc));
}

CSwooshDescription* CParticleSwooshDataFactory::LoadGeneratorDesc(CBuildContext& ctx,
                                                                  CInputStream& in) {
  if (CParticleDataFactory::GetClassID(in) != 'SWSH') {
    return nullptr;
  }
  const bool isLegacy = CParticleDataFactory::DoLegacySystemCheck(ctx, in);
  CSwooshDescription* const desc = NEW CSwooshDescription;
  desc->mIsLegacy = isLegacy;
  ctx.SetDescription(desc);
  if (!CreateSWSH(ctx, in, desc, CParticleDataFactory::GetAssetId(in))) {
    delete desc;
    return nullptr;
  }
  return desc;
}

// Without a texture it goes unused.
static inline void ReadTextureTransform(CBuildContext& ctx, CInputStream& in,
                                        const CElementTypeTexture& texture,
                                        CElementTypeTextureTransform& transform, int& wrapMode) {
  int mode;
  transform =
      CParticleDataFactory::GetTextureTransformElement(ctx, in, NEvaluator::kVC_System, mode);
  if (texture.get() == nullptr) {
    delete transform.get();
    transform = CElementTypeTextureTransform(nullptr);
  } else if (transform.get() != nullptr) {
    wrapMode = mode;
  }
}

bool CParticleSwooshDataFactory::CreateSWSH(CBuildContext& ctx, CInputStream& in,
                                            CSwooshDescription* desc, const CObjectId& id) {
  CObjectId materialInstance = CObjectId::Invalid();
  for (;;) {
    const uint input = CParticleDataFactory::GetClassID(in);
    CParticleDataFactory::GetInputHeader(ctx, in, input);
    switch (input) {
    case 'ADV0':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 0,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'ADV1':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 1,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'ADV2':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 2,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'ADV3':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 3,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'ADV4':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 4,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'ADV5':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 5,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'ADV6':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 6,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'ADV7':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 7,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'ADV8':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 8,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'AERO': {
      CElementTypeReal erosion = CParticleDataFactory::GetRealElement(ctx, in);
      const NEvaluator::EVarContext context = erosion->IsConstantAfterStart(nullptr)
                                                  ? NEvaluator::kVC_System
                                                  : NEvaluator::kVC_Particle;
      desc->mOpacityErosionVar =
          ctx.AddDefinedVar(context, NEvaluator::kVT_Real, 0x12, erosion.get());
      break;
    }
    case 'ALSC':
      CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("AlphaSourceChannel"), ctx, in, 3);
      break;
    case 'ANTH':
      CParticleDataFactory::ReadAnimatedThresholdingParticleInput(ctx, in, desc->mAnimatedThresholding);
      break;
    case 'AUDE':
      desc->SetAudioEventsDescription(CParticleDataFactory::ReadAudioEventsParticleInput(ctx, in));
      break;
    case 'BLIT':
      desc->mBLIT = CParticleDataFactory::GetBool(in);
      break;
    case 'CAV0':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Color, 0,
          ReadColorElement(ctx, in).get());
      break;
    case 'CAV1':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Color, 1,
          ReadColorElement(ctx, in).get());
      break;
    case 'CAV2':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Color, 2,
          ReadColorElement(ctx, in).get());
      break;
    case 'CAV3':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Color, 3,
          ReadColorElement(ctx, in).get());
      break;
    case 'CLRI':
      CParticleDataFactory::ReadColorIndexingParticleInput(ctx, in, desc->mColorIndexing);
      break;
    case 'CLTX':
    case 'CRND':
    case 'PEEK':
    case 'SCNV':
      CParticleDataFactory::GetBool(in);
      break;
    case 'COLR':
      desc->mColor = ReadColorElement(ctx, in);
      break;
    case 'CROS':
      desc->mCrossed = CParticleDataFactory::GetBool(in);
      break;
    case 'DBIS':
      desc->mUpdateTimeOffset = CParticleDataFactory::GetRealElementAsConst(
          rstl::string_l("DepthBias"), ctx, in, 0.0f);
      break;
    case 'DEFX':
      desc->mFogMode = CParticleDataFactory::GetBool(in);
      break;
    case 'DFLG':
      desc->mDrawFlags = CParticleDataFactory::GetCustomElement(in);
      break;
    case 'DFOG':
      desc->mFogSet = CParticleDataFactory::GetBool(in);
      break;
    case 'DVVN':
      desc->x6a_ = in.ReadUint8();
      desc->mIsInverseExposed = desc->GetDefaultInverseExposure();
      break;
    case 'EMVR':
      desc->mEmitterMover = CParticleDataFactory::GetMoverElement(ctx, in, NEvaluator::kVC_System, 0xffff);
      break;
    case 'IAV0':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Int, 0,
          CParticleDataFactory::GetIntElement(ctx, in).get());
      break;
    case 'IAV1':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Int, 1,
          CParticleDataFactory::GetIntElement(ctx, in).get());
      break;
    case 'IAV2':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Int, 2,
          CParticleDataFactory::GetIntElement(ctx, in).get());
      break;
    case 'IAV3':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Int, 3,
          CParticleDataFactory::GetIntElement(ctx, in).get());
      break;
    case 'IEXP':
      desc->mIsInverseExposed = in.ReadBool();
      break;
    case 'INTR':
      desc->mGlobalRotation = CParticleDataFactory::GetRotationElement(ctx, in);
      break;
    case 'INTS':
      desc->mGlobalScale = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'INTT':
      desc->mGlobalTranslation = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'IROT':
    case 'ROTM':
    case 'XROT':
    case 'YROT':
    case 'ZROT':
      delete CParticleDataFactory::GetRealElement(ctx, in).get();
      break;
    case 'ITEN': {
      CElementTypeReal intensity = CParticleDataFactory::GetRealElement(ctx, in);
      const NEvaluator::EVarContext context =
          CParticleDataFactory::GetIntensityVariableSpace(intensity);
      desc->mIntensityVar = ctx.AddDefinedVar(context, NEvaluator::kVT_Real, 0x10, intensity.get());
      break;
    }
    case 'IVEL':
      desc->mVelocity = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'KILL':
      desc->mEndsSystem = CParticleDataFactory::GetBoolElement(ctx, in);
      break;
    case 'LENG':
      desc->mNodeCount = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'LLRD':
      desc->mLinksRadii = CParticleDataFactory::GetBool(in);
      break;
    case 'LRAD':
      desc->mLeftRadius = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'LWQD': {
      const int count = CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("NumLengthwiseQuads"), ctx, in, 1);
      desc->mSegments = rstl::max_val(rstl::min_val(count, 10), 1);
      break;
    }
    case 'MTIN':
      in.ReadUint8();
      materialInstance = CObjectId(in);
      break;
    case 'NPOS':
      desc->mNodeOffset = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'OPCI':
      CParticleDataFactory::ReadOpacityIndexingParticleInput(ctx, in, desc->mOpacityIndexing);
      break;
    case 'ORNT':
      desc->mOrientsToView = CParticleDataFactory::GetBool(in);
      break;
    case 'PKBN': {
      const rstl::string name = CParticleDataFactory::GetString(in);
      if (!name.empty()) {
        const CStringHashedCase bone(name);
        IElement* const index = new ("NA", nullptr) CIEBoneIndex(bone, true);
        IElement* const position = new ("NA", nullptr) CVEBonePosition(CElementTypeInt(index));
        desc->mBoneIndex = CElementTypeInt(index);
        desc->mBoneTranslationVar =
            ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x18, position);
        const CElementTypeInt rotationIndex(new ("NA", nullptr) CIEBoneIndex(bone, true));
        IElement* const rotation = new ("NA", nullptr) CEBoneRotation(rotationIndex);
        desc->mBoneRotationVar =
            ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Rotation, 0xf, rotation);
      }
      break;
    }
    case 'PMTR':
      in.ReadUint8();
      desc->mParticleCustomMaterialData.reset(NEW CCustomMaterialDataDescription(NEvaluator::kVC_Particle, ctx, in));
      break;
    case 'POFS':
      desc->mOffset = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'PROT':
      desc->mOrientation = CParticleDataFactory::GetRotationElement(ctx, in);
      break;
    case 'PSCL':
      desc->mScale = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'PSLT':
      desc->mLifetime = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'PSWT':
      desc->mWarmupTicks = CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("WarmupTime"), ctx, in, 0);
      break;
    case 'PVAR':
      desc->mVariables.reset(NEW CParticleVariablesDescription(ctx, in));
      ctx.mVariables = desc->mVariables.get();
      break;
    case 'PVRS':
      desc->mShadingRate = CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("ShadingRate"), ctx, in, 0);
      break;
    case 'RAV0':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Rotation, 0,
          CParticleDataFactory::GetRotationElement(ctx, in).get());
      break;
    case 'RAV1':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Rotation, 1,
          CParticleDataFactory::GetRotationElement(ctx, in).get());
      break;
    case 'RRAD':
      desc->mRightRadius = CParticleDataFactory::GetRealElement(ctx, in);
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
      ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Rotation, input - 'RSV0',
          CParticleDataFactory::GetRotationElement(ctx, in).get());
      break;
    case 'SBDM':
      desc->mBlendMode = NParticle::swoosh_blend_to_particle_blend(CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("BlendMode"), ctx, in, 0));
      break;
    case 'SEED':
      desc->mSeed = CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("RandomSeed"), ctx, in, 0);
      break;
    case 'SFTD':
      desc->mSoftFadeVar = ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Real, 0x11,
          CParticleDataFactory::GetRealElement(ctx, in).get());
      break;
    case 'SHTM':
      desc->mShutdownMode = NParticle::EShutdownMode(in.ReadUint8());
      break;
    case 'SHTT':
      desc->mShutdownTime = ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Int, 0xa,
          CParticleDataFactory::GetIntElement(ctx, in).get());
      break;
    case 'SIDE':
      desc->mSides = CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("Sides"), ctx, in, 2);
      break;
    case 'SLBD':
      desc->mSleepBounds.reset(CParticleDataFactory::ReadSleepBoundsParticleInput(ctx, in));
      break;
    case 'SLDS': {
      const float distance = CParticleDataFactory::GetRealElementAsConst(
          rstl::string_l("SleepDistance"), ctx, in, 0.0f);
      desc->mSleepDistanceSq = distance * distance;
      break;
    }
    case 'SMTR':
      in.ReadUint8();
      desc->mSystemCustomMaterialData.reset(NEW CCustomMaterialDataDescription(NEvaluator::kVC_System, ctx, in));
      break;
    case 'SMVR':
      desc->mSystemMover = CParticleDataFactory::GetMoverElement(ctx, in, NEvaluator::kVC_System, 0xffff);
      break;
    case 'SNRA':
      desc->mSplineNodeAngle = CMath::Clamp(0.0f, CParticleDataFactory::GetReal(in), 60.0f);
      break;
    case 'SNRD':
      desc->mSplineNodeDistance = CMath::Clamp(0.0f, CParticleDataFactory::GetReal(in), 10.0f);
      break;
    case 'SPLN':
      desc->mSplineNodeCount = rstl::max_val(CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("SplineNodeCount"), ctx, in, 0), 0);
      break;
    case 'SROT':
      desc->mSROT = CParticleDataFactory::GetBool(in);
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
      ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Color, input - 'SVC0',
          CParticleDataFactory::GetColorElement(ctx, in, NEvaluator::kVC_System).get());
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
      ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Int, input - 'SVI0',
          CParticleDataFactory::GetIntElement(ctx, in).get());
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
      ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Real, input - 'SVR0',
          CParticleDataFactory::GetRealElement(ctx, in).get());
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
      ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, input - 'SVV0',
          CParticleDataFactory::GetVectorElement(ctx, in).get());
      break;
    case 'SWCS': {
      const int count = CParticleDataFactory::GetArraySize(in);
      desc->mNodeOffsets.reset(NEW CSwooshDescription::TNodeOffsets);
      for (int i = 0; i < count; ++i) {
        const CElementTypeVector offset = CParticleDataFactory::GetVectorElement(ctx, in);
        if (offset.get() == nullptr) {
          ctx.ErrorMessage(rstl::string_l("Spline node offset evaluator is null!"));
          return false;
        }
        const NEvaluator::EVarContext context =
            offset->IsConstant(nullptr) ? NEvaluator::kVC_System : NEvaluator::kVC_Particle;
        desc->mNodeOffsets->push_back(
            ctx.AddDefinedVar(context, NEvaluator::kVT_Vector, i + 0x19, offset.get()));
      }
      break;
    }
    case 'SYSR':
      desc->mSystemRotation = CParticleDataFactory::GetRotationElement(ctx, in);
      break;
    case 'SYSS':
      desc->mSystemScale = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'SYST':
      desc->mSystemTranslation = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'TEMR':
      desc->mEmitterRotation = CParticleDataFactory::GetRotationElement(ctx, in);
      break;
    case 'TEMT':
      desc->mEmitterTranslation = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'TEXA': {
      bool hasTransform = false;
      desc->mAlpha = CParticleDataFactory::GetTextureElement(ctx, in, hasTransform);
      if (IElement::IsArrayTextureEvaluator(desc->mAlpha.get())) {
        desc->mAlphaSliceVar = ctx.AddDefinedVar(
            CParticleDataFactory::GetAlphaArrayTextureSliceVariableSpace(desc->mAlpha),
            NEvaluator::kVT_Texture, 0xc, desc->mAlpha.get());
        desc->mOwnsAlpha = false;
      }
      if (hasTransform) {
        ReadTextureTransform(ctx, in, desc->mAlpha, desc->mAlphaTransform, desc->mAlphaWrapMode);
      }
      break;
    }
    case 'TEXR': {
      bool hasTransform = false;
      desc->mDiffuse = CParticleDataFactory::GetTextureElement(ctx, in, hasTransform);
      if (hasTransform) {
        ReadTextureTransform(ctx, in, desc->mDiffuse, desc->mDiffuseTransform, desc->mDiffuseWrapMode);
      }
      break;
    }
    case 'TEXW':
      desc->mTEXW = CParticleDataFactory::GetBool(in);
      break;
    case 'TIME':
      desc->mTimeScale = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'TMTR':
      in.ReadUint8();
      desc->mTextureTransforms.reset(
          NEW CTextureTransformCustomMaterialDataDescription(NEvaluator::kVC_Particle, ctx, in));
      break;
    case 'TSPN':
      desc->mTextureSpan = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'TXUP':
      desc->mTXUP = CParticleDataFactory::GetBool(in);
      break;
    case 'VAV0':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Vector, 0,
          CParticleDataFactory::GetVectorElement(ctx, in).get());
      break;
    case 'VAV1':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Vector, 1,
          CParticleDataFactory::GetVectorElement(ctx, in).get());
      break;
    case 'VAV2':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Vector, 2,
          CParticleDataFactory::GetVectorElement(ctx, in).get());
      break;
    case 'VAV3':
      ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Vector, 3,
          CParticleDataFactory::GetVectorElement(ctx, in).get());
      break;
    case 'VELM':
      desc->mVelocityMod1 = CParticleDataFactory::GetModVectorElement(ctx, in);
      break;
    case 'VLM2':
      desc->mVelocityMod2 = CParticleDataFactory::GetModVectorElement(ctx, in);
      break;
    case 'VLS1':
      desc->mVelocityMod1IsLocal = CParticleDataFactory::GetBool(in);
      break;
    case 'VLS2':
      desc->mVelocityMod2IsLocal = CParticleDataFactory::GetBool(in);
      break;
    case 'WIRE':
      desc->mIsWireframe = CParticleDataFactory::GetBool(in);
      break;
    case 'WSTP':
      desc->mWaterSortMode = CParticleDataFactory::ConvertWaterSortMode(
          NParticle::EWaterSortMode(CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("WaterSortType"), ctx, in, -1)));
      break;
    case 'XFMD':
      desc->mTransformMode = NParticle::ETransformMode(
          CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("TransformMode"), ctx, in, NParticle::kTM_EmitterOnly));
      break;
    case 'ZBUF':
      desc->mZBUF = CParticleDataFactory::GetBool(in);
      break;
    case 'ZTES':
      desc->x22c_9_ = CParticleDataFactory::GetBool(in);
      break;
    case '_END':
      desc->Compile(ctx);
      desc->InitRenderState(ctx, id, materialInstance);
      return true;
    default:
      return false;
    }
  }
}
