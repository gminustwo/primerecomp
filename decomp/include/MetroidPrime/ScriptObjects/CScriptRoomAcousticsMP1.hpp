#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// How a room echoes. Remastered keeps the GameCube game's settings and uses none of them: the effects of
// its sounds come from elsewhere.
class CScriptRoomAcousticsMP1 : public CEntityMP1 {
public:
  // The GameCube game's structures.
  struct EffectReverbHiInfo {
    inline EffectReverbHiInfo(float time, float preDelay, float damping, float coloration, float crosstalk,
                              float mix)
    : mTime(time)
    , mPreDelay(preDelay)
    , mDamping(damping)
    , mColoration(coloration)
    , mCrosstalk(crosstalk)
    , mMix(mix) {}

    float mTime;
    float mPreDelay;
    float mDamping;
    float mColoration;
    float mCrosstalk;
    float mMix;
  };
  struct EffectChorusInfo {
    inline EffectChorusInfo(float baseDelay, float variation, float period)
    : mBaseDelay(baseDelay), mVariation(variation), mPeriod(period) {}

    float mBaseDelay;
    float mVariation;
    float mPeriod;
  };
  struct EffectReverbStdInfo {
    inline EffectReverbStdInfo(float time, float preDelay, float damping, float coloration, float mix)
    : mTime(time), mPreDelay(preDelay), mDamping(damping), mColoration(coloration), mMix(mix) {}

    float mTime;
    float mPreDelay;
    float mDamping;
    float mColoration;
    float mMix;
  };
  struct EffectDelayInfo {
    inline EffectDelayInfo(int delayL, int delayR, int delayS, int feedbackL, int feedbackR, int feedbackS,
                           int outputL, int outputR, int outputS)
    : mDelayL(delayL)
    , mDelayR(delayR)
    , mDelayS(delayS)
    , mFeedbackL(feedbackL)
    , mFeedbackR(feedbackR)
    , mFeedbackS(feedbackS)
    , mOutputL(outputL)
    , mOutputR(outputR)
    , mOutputS(outputS) {}

    int mDelayL;
    int mDelayR;
    int mDelayS;
    int mFeedbackL;
    int mFeedbackR;
    int mFeedbackS;
    int mOutputL;
    int mOutputR;
    int mOutputS;
  };

  CScriptRoomAcousticsMP1(const CEntityInfoMP1& info, int volumeScale, bool revHi, bool revHiDis,
                          float revHiTime, float revHiPreDelay, float revHiDamping, float revHiColoration,
                          float revHiCrosstalk, float revHiMix, bool chorus, float baseDelay, float variation,
                          float period, bool revStd, bool revStdDis, float revStdTime, float revStdPreDelay,
                          float revStdDamping, float revStdColoration, float revStdMix, bool delay, int delayL,
                          int delayR, int delayS, int feedbackL, int feedbackR, int feedbackS, int outputL,
                          int outputR, int outputS);
  ~CScriptRoomAcousticsMP1() override = default;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void EnableAuxCallbacks();
  static void DisableAuxCallbacks();

private:
  static TAreaId sCurrentArea;

  int mVolumeScale;
  bool mRevHi;
  bool mRevHiDis;
  EffectReverbHiInfo mRevHiInfo;
  bool mChorus;
  EffectChorusInfo mChorusInfo;
  bool mRevStd;
  bool mRevStdDis;
  EffectReverbStdInfo mRevStdInfo;
  bool mDelay;
  EffectDelayInfo mDelayInfo;
};
CHECK_SIZEOF(CScriptRoomAcousticsMP1, 0x90);
