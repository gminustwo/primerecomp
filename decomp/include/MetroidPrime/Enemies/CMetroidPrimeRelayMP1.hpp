#pragma once
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/Enemies/CMetroidPrimeMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "types.h"

// Keeps what Metroid Prime is made with, makes it when its room starts, and passes messages on to
// it.
class CMetroidPrimeRelayMP1 : public CEntityMP1 {
public:
  typedef rstl::reserved_vector< CMetroidPrimeMP1::CMetroidPrimeAttackWeights, 4 > TRoomParms;

  CMetroidPrimeRelayMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CVector3f& scale,
                        const CMetroidPrimeDataMP1& parms, float f1, float f2, float f3, int w1,
                        bool b1, int w2, const CHealthInfoMP1& hInfo1, const CHealthInfoMP1& hInfo2,
                        const rstl::string& name, int w3, int w4, const TRoomParms& roomParms);
  ~CMetroidPrimeRelayMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;

  void CreateMetroidPrime(CStateManager& mgr);
  void ForwardScriptMessageToMP(EScriptObjectMessage msg, CStateManager& mgr) const;

  // The game inlines these.
  inline TUniqueId GetMetroidPrimeExoId() const { return mMpUid; }
  inline void SetMetroidPrimeExoId(TUniqueId uid) { mMpUid = uid; }
  inline const CTransform4f& GetTransform() const { return mXf; }
  inline const CVector3f& GetScale() const { return mScale; }
  inline const CMetroidPrimeDataMP1& GetParms() const { return mParms; }
  inline float GetFloat1() const { return mF1; }
  inline float GetFloat2() const { return mF2; }
  inline float GetFloat3() const { return mF3; }
  inline int GetW1() const { return mW1; }
  inline bool GetB1() const { return mB1; }
  inline int GetW2() const { return mW2; }
  inline const CHealthInfoMP1& GetHealthInfo1() const { return mHInfo1; }
  inline const CHealthInfoMP1& GetHealthInfo2() const { return mHInfo2; }
  inline const rstl::string& GetName() const { return mName; }
  inline int GetW3() const { return mW3; }
  inline int GetW4() const { return mW4; }
  inline const TRoomParms& GetRoomParms() const { return mRoomParms; }

private:
  TUniqueId mMpUid;
  CTransform4f mXf;
  CVector3f mScale;
  CMetroidPrimeDataMP1 mParms;
  float mF1;
  float mF2;
  float mF3;
  int mW1;
  bool mB1;
  int mW2;
  CHealthInfoMP1 mHInfo1;
  CHealthInfoMP1 mHInfo2;
  rstl::string mName; // a guess what it names; new in Remastered
  int mW3;
  int mW4;
  TRoomParms mRoomParms;

  friend struct SMetroidPrimeRelayMP1Layout;
};
CHECK_SIZEOF(CMetroidPrimeRelayMP1, 0x15a0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SMetroidPrimeRelayMP1Layout {
  CHECK_OFFSETOF(CMetroidPrimeRelayMP1, mMpUid, 0x1c);
  CHECK_OFFSETOF(CMetroidPrimeRelayMP1, mParms, 0x60);
  CHECK_OFFSETOF(CMetroidPrimeRelayMP1, mF1, 0x1458);
  CHECK_OFFSETOF(CMetroidPrimeRelayMP1, mName, 0x1488);
  CHECK_OFFSETOF(CMetroidPrimeRelayMP1, mRoomParms, 0x14a8);
};
#pragma clang diagnostic pop
