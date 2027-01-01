#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "types.h"

class CGenDescription;
class CInputStream;

class CPoisonInfoMP1 {
public:
  CPoisonInfoMP1(CInputStream& in, const CObjectId& id);
  CPoisonInfoMP1(const TToken< CGenDescription >& particle, const CDamageInfoMP1& damage,
                 const CMayaSpline& spline, bool flag3, float x88, CObjectId texture, float x8c,
                 float x90, bool flag0, bool flag1, bool flag2);
  inline virtual ~CPoisonInfoMP1() {}

  inline const TToken< CGenDescription >& GetParticle() const { return mParticle; }
  inline const CMayaSpline& GetSpline() const { return mSpline; }
  inline const CDamageInfoMP1& GetDamageInfo() const { return mDamageInfo; }
  inline float GetX88() const { return x88_; }
  inline float GetX8c() const { return x8c_; }
  inline float GetX90() const { return x90_; }
  inline const CObjectId& GetTexture() const { return mTexture; }
  inline bool GetFlag0() const { return xa4_0_; }
  inline bool GetFlag1() const { return xa4_1_; }
  inline bool GetFlag2() const { return xa4_2_; }
  inline bool GetFlag3() const { return xa4_3_; }

private:
  uint mPropertyCount; // always 10
  TToken< CGenDescription > mParticle;
  CDamageInfoMP1 mDamageInfo;
  CMayaSpline mSpline; // new in Remastered
  float x88_;
  float x8c_;
  float x90_;
  CObjectId mTexture;
  uchar xa4_0_ : 1;
  uchar xa4_1_ : 1;
  uchar xa4_2_ : 1;
  uchar xa4_3_ : 1; // new in Remastered

  friend struct SPoisonInfoLayout;
};

struct SPoisonInfoLayout {
  CHECK_OFFSETOF(CPoisonInfoMP1, mParticle, 0x10);
  CHECK_OFFSETOF(CPoisonInfoMP1, mDamageInfo, 0x20);
  CHECK_OFFSETOF(CPoisonInfoMP1, mSpline, 0x50);
  CHECK_OFFSETOF(CPoisonInfoMP1, x88_, 0x88);
  CHECK_OFFSETOF(CPoisonInfoMP1, mTexture, 0x94);
};
CHECK_SIZEOF(CPoisonInfoMP1, 0xa8);
