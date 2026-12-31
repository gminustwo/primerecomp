#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerControllerObjectSelectionMethod.hpp"
#include "MetroidPrime/Typedefs/ObjectSelectionMethod/IObjectSelectionMethod.hpp"

class CEntityGOC;
class CGameObjectComponent;

class CPlayerControllerObjectSelectionMethod : public IObjectSelectionMethod {
public:
  CPlayerControllerObjectSelectionMethod(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPlayerControllerObjectSelectionMethod() override;

  TYPEDEF_CLASS(PlayerControllerObjectSelectionMethod);

  SSelectionResult SelectObject(const CStateManager& mgr, const CObjectSelectorGOC& selector) override;
  bool RebuildObjectListOnSelect() override;

  struct SSelectionParams {
    SSelectionParams();
    void SetFrom(const CEntityGOC& entity); // the name is a guess

    CVector3f mPosition;
    CVector3f mForward;
    CVector3f mWanted;
    float mBestScore;
    TUniqueId mBest;
  };

  SSelectionResult SelectBestObject(const CStateManager& mgr, const CObjectSelectorGOC& selector,
                                    SSelectionParams& params) const;
  void RankTestSelection(const CStateManager& mgr, const CGameObjectComponent& component,
                         SSelectionParams& params) const;

private:
  const SLdrPlayerControllerObjectSelectionMethod& GetData() const {
    return static_cast< const SLdrPlayerControllerObjectSelectionMethod& >(*mProperties);
  }
};
CHECK_SIZEOF(CPlayerControllerObjectSelectionMethod, 0x18);
