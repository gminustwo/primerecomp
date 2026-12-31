#pragma once

#include "Kyoto/Occlusion/COcclusionData.hpp"
#include "Kyoto/Occlusion/COcclusionQueryData.hpp"
#include "rstl/key_value_vector.hpp"

namespace NOcclusion {

enum EGateState { kGS_Invalid = -1, kGS_Closed, kGS_Open }; // guesses

// The doors, as the questions need them: without the library nothing is ever put in.
class CCachedGateData {
public:
  explicit CCachedGateData(const COcclusionQueryData& queryData);

  bool IsValid() const;
  bool HasData() const;
  void SetGateState(int index, EGateState state);
  bool VersionChanged(const TDataVersion& version) const;
  void SetVersion(const TDataVersion& version);
  const TDataVersion& GetVersion() const;
  uchar* GetImplPtr() const;

private:
  int mGateCount;
  TDataVersion mVersion;
  rstl::vector< uchar, TAllocator > mMemory; // the names of these two are guesses
  rstl::rc_ptr< uchar > mImpl;
};
CHECK_SIZEOF(CCachedGateData, 0x30);

// Which doors of the loaded rooms are open.
class CQueryGateState {
public:
  class CGateStates {
  public:
    CGateStates(uchar area, int count);

    int GetGateCount() const;
    void RegisterGate(uint id, EGateState state);
    bool SetGateState(uint id, EGateState state);
    uint GetGateKey(int index) const;
    EGateState GetGateState(int index) const;
    uchar GetAreaId() const;
    bool IsValid() const;
    EGateState FindGateState(uint id) const;

  private:
    uchar mAreaId;
    rstl::key_value_vector< uint, EGateState, rstl::less< uint >, TAllocator > mStates;
  };

  CQueryGateState();

  bool IsValid() const;
  int GetGateCount() const;
  bool HasUpdates() const;
  bool HasNewAreaData() const;
  bool HasGateUpdates() const;
  void Clear();
  void NewResource(uchar area, const CObjectId& id, const COcclusionData& data);
  void AppendArea(uchar area, const COcclusionData& data);
  void PostLoadAreaUpdate(uchar area);
  void RemoveArea(uchar area);
  void RegisterGate(uint id, EGateState state);
  void SetGateState(uint id, EGateState state);
  bool UpdateCachedGateStates(const COcclusionQueryData& queryData, CCachedGateData& cache);

private:
  int mGateCount;
  TDataVersion mVersion;
  rstl::vector< rstl::ncrc_ptr< CGateStates > > mAreas;
  rstl::vector< uchar, TAllocator > mNewAreas;
  rstl::vector< rstl::pair< uint, EGateState >, TAllocator > mUpdates;
};
CHECK_SIZEOF(CQueryGateState::CGateStates, 0x30);
CHECK_SIZEOF(CQueryGateState, 0x40);

} // namespace NOcclusion
