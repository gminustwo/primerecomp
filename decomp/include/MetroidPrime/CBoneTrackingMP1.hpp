#pragma once
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAnimDataMP1;
class CBodyControllerMP1;
class CStateManager;
class CTransform4f;

// Turns one bone of a creature toward an actor or a position.
class CBoneTrackingMP1 {
public:
  enum EBoneTrackingFlags {
    kBTF_None = 0,
    kBTF_NoParent = 1,
    kBTF_NoParentOrigin = 2,
    kBTF_PitchOnly = 4,
    kBTF_ParentIk = 8,
  };

  CBoneTrackingMP1(const CAnimDataMP1& animData, const rstl::string& bone, float maxTrackingAngle,
                   float angSpeed, uint flags);

  void Update(float dt);
  void PreRender(const CStateManager& mgr, CAnimDataMP1& animData, const CTransform4f& xf,
                 const CVector3f& scale, const CBodyControllerMP1& controller);
  void PreRender(const CStateManager& mgr, CAnimDataMP1& animData, const CTransform4f& xf,
                 const CVector3f& scale, bool tracking);
  void SetActive(bool active);
  void SetTarget(TUniqueId target);
  void ClearTarget();
  TUniqueId GetTarget() const;
  void SetTargetPosition(const CVector3f& target);
  void ClearTargetPosition();
  void SetPitchOnly(bool pitchOnly);
  void DrawDebugInfo(const CAnimDataMP1& animData, const CTransform4f& xf, const CVector3f& scale,
                     const CStateManager& mgr) const;

private:
  CQuaternion mRotation;
  float x10_;
  CSegId mSegId;
  float mTime;
  float mMaxTrackingAngle;
  float mAngSpeed;
  rstl::optional_object< CVector3f > mTargetPosition;
  TUniqueId mTarget;
  bool mActive : 1;
  bool mHasTrackedRotation : 1;
  bool mNoParent : 1;
  bool mNoParentOrigin : 1;
  bool mPitchOnly : 1;
  bool mParentIk : 1;
};
CHECK_SIZEOF(CBoneTrackingMP1, 0x3c);
