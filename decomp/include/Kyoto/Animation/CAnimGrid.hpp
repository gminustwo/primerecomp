#pragma once

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CGridGeoInfo.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CVector2f;

// Animations between which two parameters blend. The names of the fields are guesses.
class CAnimGrid : public CAnim {
public:
  CAnimGrid(int count, const CAnim::SBaseInfo& info);
  ~CAnimGrid() override;
  static CAnimGrid* New(int count, const CAnim::SBaseInfo& info);
  static CAnimGrid* Load(CDataStream& in, const CAnim::SBaseInfo& info);
  void ReadIntoMemory(CDataStream& in);

  CGraphNode* Play(CChar& chr, const CAnimParms& parms) const override;
  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const override;
  float GetNativeDuration(const CChar& chr) const override;
  const CAnimTransTarget* GetTransition() const override;
  const CAnimTransFade* GetFade() const override;
  void SetTransition(const CAnimTransTarget* transition) override;
  void SetFade(const CAnimTransFade* fade) override;
  void SetEventStream(const CEventStream* events) override;
  const CEventStream* GetEventStream() const override;
  bool GatherActionIds(const CCharInfo& info, rstl::vector< int >& ids) const override;
  float GetAvgVelocityMag(const CChar& chr) const override;
  uchar GetAvgMovement(CCoordsNoScale* movement, const CChar& chr) const override;

  bool GetActiveBlend(const CChar& chr, NGridGeo::SBlendSet& blend) const;
  bool SetGridParams(CChar& chr, const CVector2f& parms) const;

  // The game inlines these; the names are guesses.
  inline const CGridGeoInfo* GetGeoInfo() const { return mGeoInfo.get(); }
  inline const CGridPointData& GetPointData() const { return mGeoInfo->GetPointData(); }
  inline int GetAnimCount() const { return mAnimCount; }
  inline int GetParamCount() const { return mParamCount; }
  inline uint GetParam(int idx) const { return mParams[idx]; }
  inline int GetAnimId(int idx) const { return Anims()[idx]; }

private:
  inline int* Anims() const { return reinterpret_cast< int* >(const_cast< CAnimGrid* >(this) + 1); }

  rstl::single_ptr< CGridGeoInfo > mGeoInfo;
  int mAnimCount;
  int mParamCount;
  uint mParams[2]; // the nodes of the character with the parameters
  const CAnimTransTarget* mTransition;
  const CAnimTransFade* mFade;
  // The numbers of the animations follow.
};
CHECK_SIZEOF(CAnimGrid, 0x48);
