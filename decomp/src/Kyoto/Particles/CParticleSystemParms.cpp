#include "Kyoto/Particles/CParticleSystemParms.hpp"

#include "Kyoto/Particles/CParticleSceneNodes.hpp"

IParticleRenderNodeBuilder::~IParticleRenderNodeBuilder() {}

// The names in here are guesses.
namespace {

class CEngineParticleRenderNodeBuilder : public IParticleRenderNodeBuilder {
public:
  CParticleSceneNodeProxy* BuildNode(const CParticleSceneNodeCreateData& data,
                                     const rstl::ncrc_ptr< CSceneProxy >& scene, bool active) const override {
    return CParticleSceneNodeProxy::Build(data, scene, active);
  }
  CParticleGroupSceneNodeProxy* BuildGroupNode(const CParticleGroupSceneNodeCreateData& data,
                                               const rstl::ncrc_ptr< CSceneProxy >& scene,
                                               bool active) const override {
    return CParticleGroupSceneNodeProxy::Build(data, scene, active);
  }
};

[[clang::no_destroy]] const CEngineParticleRenderNodeBuilder sEngineBuilder;

} // namespace

const IParticleRenderNodeBuilder* CParticleSystemParms::spDefaultParticleNodeBuilder = &sEngineBuilder;

CParticleSystemParms::CParticleSystemParms(ESpecialInit) : CParticleSystemParms(CCoords::sIdentity) {}

CParticleSystemParms::CParticleSystemParms(const CCoords& coords)
: mEmit(true)
, mEnabled(true)
, mLightsEnabled(true)
, x0_3_(false)
, mNoGroupNode(false)
, x0_5_(false)
, x0_6_(false)
, x0_7_(false)
, mSeed(99)
, mCoords(coords)
, mColor(CColor4f16::White())
, mModulationColor(-1)
, mLighting(CModelLightingData::Default())
, mParent(nullptr)
, x50_(nullptr)
, mNodeBuilder(spDefaultParticleNodeBuilder)
, mShutdownMode(NParticle::kSM_Default)
, mAreaAssetId(CObjectId::Invalid())
, mOwnerId(0) {}

CParticleSystemParms::CParticleSystemParms(const CParticleSystemParms& other) = default;

CParticleSystemParms::~CParticleSystemParms() {}

const IParticleRenderNodeBuilder* CParticleSystemParms::GetEngineParticleRenderNodeBuilder() {
  return &sEngineBuilder;
}
