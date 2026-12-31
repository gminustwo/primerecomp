#include "Kyoto/Particles/CDecal.hpp"

#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/reserve_more.hpp"

static const CVector3f skDefaultSize(1.f, 1.f, NRenderDebugDefaults::skShotDecalBoxHeight);
static const int skForever = 0x1000000;

// The names of these are guesses: the game inlines them.
static inline void set_time(NEvaluator::CVarContext& ctx, int time, int lifetime) {
  NEvaluator::CVarContextTime& own = ctx.mTimes[0];
  own.mTime = time;
  own.mLifetime = lifetime;
  own.mLifetimeReal = float(lifetime);
  own.UpdateLifetimeTweenValues(time);
}

static inline CRelAngle get_angle(const CElementTypeReal& element, const NEvaluator::CVarContext& ctx, int frame) {
  float degrees = 0.f;
  element->GetValue(ctx, frame, degrees);
  return CRelAngle::FromDegrees(degrees);
}

CDecal::CDecal(const TToken< CDecalDescription >& desc, uint seed, const CTransform4f& xf, const CUnitVector3f&)
: mDescription(desc)
, mRandom(seed)
, mTransform(xf)
, mPictureTransform(xf)
, mPictureSize(skDefaultSize)
, mPictureLifetime(0)
, mModelLifetime(0)
, mFrame(0)
, mTime(0.0)
, mRotation(CRelAngle::FromRadians(0.f))
, mDone(0)
, mModelRotation(CVector3f::skZeroVector) {
  mPictureSize.SetZ(NParticle::get_decal_box_height());
  if (mDescription->mSystemVars.get() != nullptr) {
    mVariables.resize(ulong(uint(mDescription->mSystemVars->GetVarCount())), 0.f);
  }
  NEvaluator::CVarContext ctx(nullptr, mVariables.data(), nullptr, mRandom);
  if (mDescription->mMSTL.get() != nullptr) {
    mDescription->mMSTL->GetValue(ctx, 0, mPictureLifetime);
  }
  set_time(ctx, 0, mPictureLifetime);
  if (mDescription->mSystemVars.get() != nullptr) {
    mDescription->mSystemVars->Init(ctx, mVariables.data());
  }
  if (mDescription->mMSTR.get() != nullptr) {
    mRotation = get_angle(mDescription->mMSTR, ctx, 0);
    mPictureTransform = mTransform * CTransform4f::RotateZ(mRotation);
  }
  if (mDescription->mMSTW.get() != nullptr) {
    mDescription->mMSTW->GetValue(ctx, 0, mPictureSize[0]);
  }
  if (mDescription->mMSTH.get() != nullptr) {
    mDescription->mMSTH->GetValue(ctx, 0, mPictureSize[1]);
  } else {
    mPictureSize.SetY(mPictureSize.GetX());
  }
  if (mDescription->mDMDL.valid()) {
    if (mDescription->mDLFT.get() != nullptr) {
      mDescription->mDLFT->GetValue(ctx, 0, mModelLifetime);
    } else {
      mModelLifetime = skForever;
    }
    if (mDescription->mDMRT.get() != nullptr) {
      mDescription->mDMRT->GetValue(ctx, 0, mModelRotation);
    }
  } else {
    mDone |= kD_Model;
  }
}

void CDecal::Update(double dt) {
  double left = CParticleValues::skTickTimePrecisionInv *
                __builtin_floor(CParticleValues::skSecondsToTickPrecision * dt + 0.5);
  if (left <= 0.0) {
    return;
  }
  double frame = double(mFrame);
  do {
    const double step = 1.0 < left ? 1.0 : left;
    if (!(mTime - frame + step < 1.0)) {
      if (mFrame >= mModelLifetime) {
        mDone |= kD_Model;
      }
      if (mFrame >= mPictureLifetime) {
        mDone |= kD_Picture;
      }
      ++mFrame;
      if (IsDone()) {
        return;
      }
      NEvaluator::CVarContext ctx(nullptr, mVariables.data(), nullptr, mRandom);
      set_time(ctx, mFrame, mPictureLifetime);
      if (mDescription->mSystemVars.get() != nullptr) {
        mDescription->mSystemVars->Update(ctx, mVariables.data());
      }
      if (mDescription->mMSTR.get() != nullptr) {
        mPictureTransform = mTransform * CTransform4f::RotateZ(get_angle(mDescription->mMSTR, ctx, mFrame));
      }
      if (mDescription->mDMDL.valid() && (mDone & kD_Model) == 0) {
        set_time(ctx, mFrame, mModelLifetime);
      }
      frame += 1.0;
    }
    left -= step;
    mTime += step;
  } while (left > 0.0);
}

void CDecal::UpdateMaterialData(TOverrides& out) {
  const CElementTypeReal alphas[2] = {mDescription->mDUL1, mDescription->mDUL2};
  for (int i = 0; i < 2; ++i) {
    const CCustomMaterialDataDescription* const customData = mDescription->mLayers[i].mCustomData.get();
    const CTextureTransformCustomMaterialDataDescription* const transforms =
        mDescription->mLayers[i].mTextureTransforms.get();
    if (customData == nullptr && transforms == nullptr) {
      continue;
    }
    NEvaluator::CVarContext ctx(nullptr, mVariables.data(), nullptr, mRandom);
    set_time(ctx, mFrame, mPictureLifetime);

    // One that nobody has anymore, or another one.
    rstl::ncrc_ptr< CDecalMaterialOverride > data;
    for (int j = 0; j < mOverrides[i].size(); ++j) {
      if (mOverrides[i][j].unique()) {
        data = mOverrides[i][j];
        break;
      }
    }
    if (data.get() == nullptr) {
      data.reset(NEW CDecalMaterialOverride());
      if (customData != nullptr) {
        const CMaterialInstanceData* material = nullptr;
        const CToken* const token = mDescription->mLayers[i].mMaterial.get();
        if (token != nullptr && token->HasLoaded()) {
          TToken< NMaterialInstance::CMaterialInstanceResource > loaded(*token);
          const NMaterialInstance::CMaterialInstanceResource* const resource = loaded.GetT();
          if (resource->IsLoadedAndReady()) {
            material = resource->GetData();
          }
        }
        data->mMaterialData = customData->BuildUniformMaterialData(ctx, material);
      }
      rstl::reserve_more(mOverrides[i], 1);
      mOverrides[i].push_back(data);
    }

    data->mAlpha = 1.f;
    if (alphas[i].get() != nullptr) {
      alphas[i]->GetValue(ctx, mFrame, data->mAlpha);
    }
    if (data->mAlpha > 0.f) {
      if (customData != nullptr) {
        customData->FillInUniformMaterialData(ctx, *data->mMaterialData);
      }
      if (transforms != nullptr) {
        data->mTextureTransforms.resize(int(transforms->GetPerElementStorageSizeInVector4fs()),
                                        CVector4f::skZeroVector);
        rstl::memory_array< CVector4f > to(data->mTextureTransforms.data(),
                                           ulong(long(data->mTextureTransforms.size())));
        transforms->FillInSystemTextureTransformMaterialData(ctx, to);
      }
    }
    out[i] = rstl::move(data);
  }
}
