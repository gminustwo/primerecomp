#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "types.h"

class CParticleGen;
class IParticleRenderNodeBuilder;

// Gives the scene node of the effect that has it to those it starts. The name is a guess.
class IParticleGroupNodeSource;

// What a particle effect is made with. The names of the members are guesses.
class CParticleSystemParms {
public:
  enum ESpecialInit { kSI_Default };

  CParticleSystemParms(ESpecialInit);
  CParticleSystemParms(const CCoords& coords);
  CParticleSystemParms(const CParticleSystemParms& other);
  ~CParticleSystemParms();

  static const IParticleRenderNodeBuilder* GetEngineParticleRenderNodeBuilder();

  bool mEmit : 1;
  bool mEnabled : 1;
  bool mLightsEnabled : 1;
  bool x0_3_ : 1;
  bool mNoGroupNode : 1;
  bool x0_5_ : 1;
  bool x0_6_ : 1;
  bool x0_7_ : 1;
  uint mSeed;
  CCoords mCoords;
  CColor4f16 mColor;
  int mModulationColor; // a CColor4i
  CModelLightingData mLighting;
  CParticleGen* mParent;
  rstl::intrusive_ptr< CParticleExternalData > mExternalData;
  void* x50_;
  const IParticleRenderNodeBuilder* mNodeBuilder;
  NParticle::EShutdownMode mShutdownMode;
  CObjectId mAreaAssetId;
  uint mOwnerId;

  static const IParticleRenderNodeBuilder* spDefaultParticleNodeBuilder;
};
CHECK_SIZEOF(CParticleSystemParms, 0x78);
CHECK_OFFSETOF(CParticleSystemParms, mParent, 0x40);
CHECK_OFFSETOF(CParticleSystemParms, mAreaAssetId, 0x64);
