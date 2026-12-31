#pragma once

#include "Kyoto/Graphics/CTonemapContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/ExposureUsage.hpp"
#include "Kyoto/Graphics/STonemapParams.hpp"
#include "Kyoto/Math/CGaussianConvergenceCVector3f.hpp"
#include "MetroidPrime/CBacklightManager.hpp"
#include "MetroidPrime/CBloomEffectManager.hpp"
#include "MetroidPrime/CChromaticAberrationManager.hpp"
#include "MetroidPrime/CColorGradeManager.hpp"
#include "MetroidPrime/CHeatDistortionHintManager.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAutoExposureHintGOC;
class CStateManager;
class CTonemapGOC;

namespace NPostFXManager {
enum ETransitionType { kTT_Immediate, kTT_Gradual }; // the names of the values are guesses

struct SAutoExposureEntityData {
  inline SAutoExposureEntityData(TUniqueId id, ETransitionType transition) : mId(id), mTransition(transition) {}

  inline bool operator==(const TUniqueId& id) const { return mId == id; }

  TUniqueId mId;
  ETransitionType mTransition; // the next update's
};
} // namespace NPostFXManager

// What happens to the picture once it is drawn. The tone mapping and the exposure hint that count are those of the
// current area or, if it has none, of the next area around it.
class CPostFXManager {
public:
  CPostFXManager(const rstl::ncrc_ptr< CSceneProxy >& scene);
  virtual ~CPostFXManager();

  void Update(CStateManager& mgr, float dt);
  void UpdateForShutdown();
  void SetExposureBias(float bias);
  float GetInverseExposure(EExposureUsage usage) const;
  void RegisterTonemapObject(const CTonemapGOC& tonemap);
  void UnregisterTonemapObject(const CTonemapGOC& tonemap);
  void RegisterAutoExposureHintObject(const CAutoExposureHintGOC& hint, NPostFXManager::ETransitionType transition);
  void UnregisterAutoExposureHintObject(const CAutoExposureHintGOC& hint);

  // The game inlines these; the names are guesses.
  inline CColorGradeManager& ColorGradeManager() { return mColorGradeManager; }
  inline CBloomEffectManager& BloomEffectManager() { return mBloomEffectManager; }
  inline CBacklightManager& BacklightManager() { return mBacklightManager; }
  inline CChromaticAberrationManager& ChromaticAberrationManager() { return mChromaticAberrationManager; }
  inline CHeatDistortionHintManager& HeatDistortionHintManager() { return mHeatDistortionHintManager; }

private:
  // The first one of the highest priority comes first.
  typedef rstl::key_value_vector< int, NPostFXManager::SAutoExposureEntityData, rstl::greater< int > > TEntities;
  enum ETonemapTransition { kTT_None = -1, kTT_Still, kTT_Going }; // the names are guesses

  void UpdateTonemapping(CStateManager& mgr, float dt);
  void BuildTonemapProxy();
  void TransitionTonemapParams(const STonemapParams& params, float dt);
  void SetAutoExposureTransitionTypeById(const TUniqueId& id, NPostFXManager::ETransitionType transition);
  NPostFXManager::ETransitionType GetAutoExposureTransitionTypeFromId(const TUniqueId& id); // -1 without one
  void ClearSnapTransitions();

  rstl::ncrc_ptr< CSceneProxy > mScene;
  ETonemapTransition mTransition;
  float mTransitionProgress;
  rstl::single_ptr< CTonemapContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mTonemapNode;
  TEntities mTonemaps;
  STonemapParams mTransitionFrom;
  STonemapParams mTonemapParams;
  STonemapEvalParams mTonemapEvalParams;
  TEntities mAutoExposureHints;
  float mExposureBias; // nothing reads it
  rstl::single_ptr< CGaussianConvergenceCVector3f > mExposure; // the first two of the parameters
  CColorGradeManager mColorGradeManager;
  CBloomEffectManager mBloomEffectManager;
  CBacklightManager mBacklightManager;
  CChromaticAberrationManager mChromaticAberrationManager;
  CHeatDistortionHintManager mHeatDistortionHintManager;

  friend struct SPostFXManagerLayout;
};
CHECK_SIZEOF(CPostFXManager, 0x2750);

struct SPostFXManagerLayout {
  CHECK_OFFSETOF(CPostFXManager, mTonemaps, 0x28);
  CHECK_OFFSETOF(CPostFXManager, mTransitionFrom, 0x50);
  CHECK_OFFSETOF(CPostFXManager, mTonemapEvalParams, 0x80);
  CHECK_OFFSETOF(CPostFXManager, mAutoExposureHints, 0xd0);
  CHECK_OFFSETOF(CPostFXManager, mExposureBias, 0xf8);
  CHECK_OFFSETOF(CPostFXManager, mColorGradeManager, 0x108);
  CHECK_OFFSETOF(CPostFXManager, mBloomEffectManager, 0xaa0);
  CHECK_OFFSETOF(CPostFXManager, mBacklightManager, 0x1448);
  CHECK_OFFSETOF(CPostFXManager, mChromaticAberrationManager, 0x1d88);
  CHECK_OFFSETOF(CPostFXManager, mHeatDistortionHintManager, 0x2710);
};
