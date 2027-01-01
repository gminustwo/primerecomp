#pragma once

#include "Kyoto/Animation/CGraphNode.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAnim;
class CAnimParms;
class CPooledName;

// A node that plays an animation. The names of the fields are guesses.
class CGraphAnim : public CGraphNode {
public:
  CGraphAnim(const CAnim* anim, const CAnimParms& parms, NAnim::EGraphNodeType type, EGraphNodeStructureType structure);
  ~CGraphAnim() override = 0;

  bool IsAnimOver(const CChar& chr, int animId, float time) const override;
  CGraphNode* FadeOut(CChar& chr) override;
  CGraphNode* FadeIn(CChar& chr, CGraphFade* fade) override;
  CGraphNodePath* GetAnimPath(int animId, CGraphNodePath& path) const override;

  virtual rstl::optional_object< float > GetTimeRemaining(const CChar& chr, bool cycles) const = 0;
  // Takes off how long it still plays, false if that is all of it.
  virtual bool GetAdvanceTimeRemaining(const CChar& chr, CTime32& time, float rate) const;
  virtual int GetLoopCount() const = 0;
  virtual void SetPhase(CChar& chr, double phase) = 0;
  virtual float GetPhase(const CChar& chr, bool cycles) const = 0;
  virtual int GetLooping() const = 0; // CAnimValues::ELoopFlags
  virtual bool SetAnimRate(float rate) = 0;
  virtual bool ContinuePlayback(CChar& chr, const CGraphNodePath& path, const CAnimParms& parms);
  virtual bool SetAnimBlend(float blend);
  virtual bool SkipAnimMovement() = 0;

  const CPooledName& GetAnimName() const;
  static CTime32 FindTimeOfUserEvent_Deprecated(const CChar& chr, const CGraphAnim* anim, uint event);
  static const float GetAnimBlendFactor(const CGraphNode* node);

  // The game inlines these; the names are guesses.
  inline const CAnim* GetAnim() const { return mAnim; }
  inline float GetAnimBlend() const { return mBlend; }

protected:
  const CAnim* mAnim;
  float mBlend;
};
CHECK_SIZEOF(CGraphAnim, 0x30);
