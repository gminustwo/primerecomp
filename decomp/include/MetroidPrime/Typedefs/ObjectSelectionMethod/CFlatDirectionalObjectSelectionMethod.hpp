#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlatDirectionalObjectSelectionMethod.hpp"
#include "MetroidPrime/Typedefs/ObjectSelectionMethod/IObjectSelectionMethod.hpp"

class CGameObjectComponent;

// The nearest one in the direction the player looks, seen from above.
class CFlatDirectionalObjectSelectionMethod : public IObjectSelectionMethod {
public:
  CFlatDirectionalObjectSelectionMethod(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFlatDirectionalObjectSelectionMethod() override;

  TYPEDEF_CLASS(FlatDirectionalObjectSelectionMethod);

  SSelectionResult SelectObject(const CStateManager& mgr, const CObjectSelectorGOC& selector) override;
  bool RebuildObjectListOnSelect() override;

  struct STargetSelectionParams {
    // The names are guesses. Without a wanted direction it's the forward one.
    STargetSelectionParams(TUniqueId best, float bestScore, float minCosine, float halfWidth,
                           const CVector3f& forward, float param6, const CVector3f& wanted, const CVector3f& position);

    TUniqueId mBest;
    float mBestScore;
    float mMinCosine;
    float mHalfWidth;
    float x10_;
    CVector3f mDirection;
    CVector3f mPosition;
  };

  SSelectionResult SelectBestObject(const CStateManager& mgr, const CObjectSelectorGOC& selector,
                                    STargetSelectionParams& params) const;
  void ScoreTarget(STargetSelectionParams& params, const CGameObjectComponent& component) const;
  float ScoreFromAngleAndDistance(float cosine, float distance) const;

private:
  const SLdrFlatDirectionalObjectSelectionMethod& GetData() const {
    return static_cast< const SLdrFlatDirectionalObjectSelectionMethod& >(*mProperties);
  }
};
CHECK_SIZEOF(CFlatDirectionalObjectSelectionMethod, 0x18);
