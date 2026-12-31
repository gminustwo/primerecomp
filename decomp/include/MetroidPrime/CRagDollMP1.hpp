#pragma once
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimDataMP1;
class CModelDataMP1;
class CStateManager;
class CTransform4f;

// A dead creature's body: balls held together by distances.
class CRagDollMP1 {
public:
  CRagDollMP1(const rstl::intrusive_ptr< CCharSolver >& solver, float normalGravity, float floatingGravity,
              float overTime, uint flags);
  virtual ~CRagDollMP1();
  virtual void Prime(CStateManager& mgr, const CTransform4f& xf, CModelDataMP1& modelData);
  virtual void Update(CStateManager& mgr, float dt, float waterTop);
  virtual void PreRender(const CVector3f& pos, CModelDataMP1& modelData);

  void Render(const CStateManager& mgr) const;
  CAABox GetRenderBounds() const;
  void RS14_ClearVelocity();

  inline bool IsPrimed() const { return mPrimed; }
  inline bool WillContinueSmallMovements() const { return mContinueSmallMovements; }
  inline bool IsOver() const { return mOver; }
  inline void SetNoOverTimer(bool b) { mNoOverTimer = b; }
  inline void SetContinueSmallMovements(bool b) { mContinueSmallMovements = b; }
  inline void SetGrowingFriction(bool b) { mGrowingFriction = b; }
  inline uint GetImpactCount() const { return mImpactCount; }

protected:
  class CRagDollParticle {
    friend class CRagDollMP1;

  public:
    inline CRagDollParticle(const CSegId& id, const CVector3f& curPos, float radius, const CVector3f& prevPos)
    : mId(id)
    , mCurPos(curPos)
    , mRadius(radius)
    , mPrevPos(prevPos)
    , mVelocity(0.f, 0.f, 0.f)
    , mImpactResponseDelta(0.f, 0.f, 0.f)
    , mImpactFrameVel(0.f)
    , mFriction(0.1f)
    , mImpactPending(false)
    , x40_1_(false) {}
    inline const CSegId& GetBone() const { return mId; }
    inline const CVector3f& GetPosition() const { return mCurPos; }
    inline CVector3f& Position() { return mCurPos; }
    inline const CVector3f& GetVelocity() const { return mVelocity; }
    inline CVector3f& Velocity() { return mVelocity; }
    inline float GetRadius() const { return mRadius; }

  private:
    CSegId mId;
    CVector3f mCurPos;
    float mRadius;
    CVector3f mPrevPos;
    CVector3f mVelocity; // the forces of a frame
    CVector3f mImpactResponseDelta;
    float mImpactFrameVel;
    float mFriction; // of what lies on something; the name is a guess
    bool mImpactPending : 1;
    bool x40_1_ : 1;
  };
  CHECK_SIZEOF(CRagDollParticle, 0x44);

  class CRagDollLengthConstraint {
  public:
    enum EInequalityType { kIT_Exact, kIT_Min, kIT_Max };

    inline CRagDollLengthConstraint(CRagDollParticle* p1, CRagDollParticle* p2, float length, EInequalityType type)
    : mP1(p1)
    , mP2(p2)
    , mLength(length)
    , mType(type) {}
    void Update();
    inline float GetLength() const { return mLength; }

  private:
    CRagDollParticle* mP1;
    CRagDollParticle* mP2;
    float mLength;
    EInequalityType mType;
  };
  CHECK_SIZEOF(CRagDollLengthConstraint, 0x18);

  class CRagDollJointConstraint {
  public:
    inline CRagDollJointConstraint(CRagDollParticle* p1, CRagDollParticle* p2, CRagDollParticle* p3,
                                   CRagDollParticle* p4, CRagDollParticle* p5, CRagDollParticle* p6)
    : mP1(p1)
    , mP2(p2)
    , mP3(p3)
    , mP4(p4)
    , mP5(p5)
    , mP6(p6) {}
    void Update();

  private:
    CRagDollParticle* mP1; // the shoulders' plane
    CRagDollParticle* mP2;
    CRagDollParticle* mP3;
    CRagDollParticle* mP4; // shoulder
    CRagDollParticle* mP5; // elbow
    CRagDollParticle* mP6; // wrist
  };
  CHECK_SIZEOF(CRagDollJointConstraint, 0x30);

  class CRagDollPlaneConstraint {
  public:
    inline CRagDollPlaneConstraint(CRagDollParticle* p1, CRagDollParticle* p2, CRagDollParticle* p3,
                                   CRagDollParticle* p4, CRagDollParticle* p5)
    : mP1(p1)
    , mP2(p2)
    , mP3(p3)
    , mP4(p4)
    , mP5(p5) {}
    void Update();

  private:
    CRagDollParticle* mP1;
    CRagDollParticle* mP2;
    CRagDollParticle* mP3;
    CRagDollParticle* mP4;
    CRagDollParticle* mP5;
  };
  CHECK_SIZEOF(CRagDollPlaneConstraint, 0x28);

  void AccumulateForces(float dt, float waterTop);
  void AddParticle(const CSegId& id, const CVector3f& prevPos, const CVector3f& curPos, float radius);
  void AddLengthConstraint(int i1, int i2);
  void AddLengthConstraint(int i1, int i2, float length);
  void AddMinLengthConstraint(int i1, int i2, float length);
  void AddMaxLengthConstraint(int i1, int i2, float length);
  void AddJointConstraint(int i1, int i2, int i3, int i4, int i5, int i6);
  void AddPlaneConstraint(int i1, int i2, int i3, int i4, int i5);
  CQuaternion BoneAlign(CAnimDataMP1& animData, int i1, int i2, const CQuaternion& rotation);
  void CheckStatic(float dt);
  void ClearForces();
  void SatisfyConstraints(CStateManager& mgr);
  bool SatisfyWorldConstraints(CStateManager& mgr, int pass);
  void SatisfyWorldConstraintsOnConstruction(CStateManager& mgr);
  void Verlet(float dt);

  inline void SetNumParticles(int num) { mParticles.reserve(num); }
  inline void SetNumLengthConstraints(int num) { mLengthConstraints.reserve(num); }
  inline void SetNumJointConstraints(int num) { mJointConstraints.reserve(num); }
  inline float GetConstraintLength(int i) const { return mLengthConstraints[i].GetLength(); }

  rstl::vector< CRagDollParticle > mParticles;
  rstl::vector< CRagDollLengthConstraint > mLengthConstraints;
  rstl::vector< CRagDollJointConstraint > mJointConstraints;
  rstl::vector< CRagDollPlaneConstraint > mPlaneConstraints;
  rstl::intrusive_ptr< CCharSolver > mSolver;
  float mNormalGravity;
  float mFloatingGravity;
  uint mImpactCount;
  float mOverTimer;
  float mImpactVel;
  CVector3f mAverageVel;
  float mAngTimer;
  bool mPrevMovingSlowly : 1;
  bool mOver : 1;
  bool mPrimed : 1;
  bool mContinueSmallMovements : 1;
  bool mNoOverTimer : 1;
  bool mNoAiCollision : 1;
  bool mGrowingFriction : 1; // guess; the constructor leaves it alone
};
CHECK_SIZEOF(CRagDollMP1, 0x78);
