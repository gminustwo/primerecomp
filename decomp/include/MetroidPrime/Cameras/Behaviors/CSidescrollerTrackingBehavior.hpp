#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

struct SLdrSidescrollerTrackingBehaviorData;

// Picks what a side-scroller camera looks at, and knows where all the others are.
class CSidescrollerTrackingBehavior : public CCameraBehavior {
public:
  class CMultiplayerInfo {
  public:
    CMultiplayerInfo(bool useSecondaryBounds, bool ignorePrimary);
    ~CMultiplayerInfo();

    void Reset(CStateManager& mgr, const CGameCamera& camera, TUniqueId watched);
    void Update(CStateManager& mgr, const CGameCamera& camera, float dt, TUniqueId watched);

    // The game inlines these; the names are guesses.
    inline bool HasOtherTargets() const { return mHasOtherTargets; }
    inline const CAABox& GetBounds() const { return mBounds; }
    inline float GetSideOffset() const { return mSideOffset; }
    inline float GetLastSideOffset() const { return mLastSideOffset; }
    inline float GetHeightOffset() const { return mHeightOffset; }
    inline float GetLastHeightOffset() const { return mLastHeightOffset; }

  private:
    void UpdateInfo(CStateManager& mgr, const CGameCamera& camera, TUniqueId watched);

    bool mHasOtherTargets;
    float mSideOffset; // from the watched one, as the camera sees it
    float mLastSideOffset;
    float mHeightOffset;
    float mLastHeightOffset;
    rstl::optional_object< float > mGroundHeight; // the highest of the others'
    CAABox mBounds;
    bool mUseSecondaryBounds;
    bool mIgnorePrimary;
  };
  CHECK_SIZEOF(CMultiplayerInfo, 0x38);

  CSidescrollerTrackingBehavior(const SLdrSidescrollerTrackingBehaviorData& data);
  ~CSidescrollerTrackingBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera,
              SCameraState& state) override;

  // The game inlines these; the names are guesses.
  inline const CMultiplayerInfo& GetMultiplayerInfo() const { return mMultiplayerInfo; }
  inline bool HasWatchedObjectChanged() const { return mWatchedObjectChanged; }

private:
  void SelectWatchedObject(CStateManager& mgr, const CGameCamera& camera, SCameraState& state);
  void ResetInformation(CStateManager& mgr, const CGameCamera& camera, SCameraState& state);
  TUniqueId SelectLeadTarget(const CStateManager& mgr, const CGameCamera& camera,
                             TUniqueId current) const;
  TUniqueId SelectTargetByPriority(const CStateManager& mgr, const CGameCamera& camera) const;
  void SetWatchedObject(CStateManager& mgr, TUniqueId id, SCameraState& state);
  bool IsInPreventTargetTrigger(const CStateManager& mgr, TUniqueId id) const;

  const SLdrSidescrollerTrackingBehaviorData& mData;
  CMultiplayerInfo mMultiplayerInfo;
  rstl::vector< TUniqueId > mPreventTargetTriggers;
  bool mWatchedObjectChanged;
};
CHECK_SIZEOF(CSidescrollerTrackingBehavior, 0x68);
