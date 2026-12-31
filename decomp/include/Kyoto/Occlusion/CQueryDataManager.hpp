#pragma once

#include "Kyoto/Occlusion/CCachedQueryData.hpp"
#include "Kyoto/Occlusion/CMetaData.hpp"
#include "Kyoto/Occlusion/COcclusionNodeDataCollection.hpp"
#include "Kyoto/Occlusion/CQueryGateState.hpp"

namespace NOcclusion {

enum EStreamQueryDataCode { kSQC_Success }; // guesses, like those below
enum EUniqueQueryDataCode { kUQC_Success };

bool unique_data_type(EQueryDataUsage usage);
bool verify_unique_data(EUniqueQueryDataCode code);
bool verify_stream_data(EStreamQueryDataCode code);

// Keeps the data for the questions in step with the rooms that are loaded.
class CQueryDataManager {
public:
  class IQueryDataBuilder {
  public:
    enum EResult { kR_None = -1, kR_Unchanged, kR_Failed, kR_Changed };

    virtual ~IQueryDataBuilder();
    virtual EResult Update(ESceneQueryUsage usage, CQueryDataState& state, const COcclusionData& data) = 0;
    virtual rstl::rc_ptr< COcclusionQueryData > GetData() const = 0;
  };

  // All data at once.
  class CUniqueQueryDataBuilder : public IQueryDataBuilder {
  public:
    class CUniqueQueryData : public COcclusionQueryData {
    public:
      CUniqueQueryData(const TDataVersion& version, const rstl::rc_ptr< CCachedQueryData >& cache);
      ~CUniqueQueryData() override;
      bool IsValid() const override;
      void InitializeQuery(uchar& query) const override;
      int SetPathQueryMemory(uchar& query, TDataStream& memory) const override;
      int GetTomeCount() const override;
      int GetSize(int tome) const override;
      int GetSize() const override;
      int GetObjectCount() const override;
      int GetGateCount() const override;
      int GetGateStateSize() const override;
      int FindGateIndex(uint id) const override;
      uint GetOcclusionId(int index) const override;
      int GetOcclusionIds(int object, TIdVector& ids) const override;

    private:
      uchar* mImpl;
    };

    CUniqueQueryDataBuilder();
    ~CUniqueQueryDataBuilder() override;
    EResult Update(ESceneQueryUsage usage, CQueryDataState& state, const COcclusionData& data) override;
    rstl::rc_ptr< COcclusionQueryData > GetData() const override;
    bool IsQueryDataValid() const;

  private:
    EResult mResult;
    rstl::rc_ptr< COcclusionQueryData > mData;
  };

  // A piece for each room.
  class CStreamQueryDataBuilder : public IQueryDataBuilder {
  public:
    class CStreamQueryData : public COcclusionQueryData {
    public:
      CStreamQueryData(uchar* impl, const TDataVersion& version, const rstl::rc_ptr< CCachedQueryData >& cache);
      ~CStreamQueryData() override;
      bool IsValid() const override;
      void InitializeQuery(uchar& query) const override;
      int SetPathQueryMemory(uchar& query, TDataStream& memory) const override;
      int GetTomeCount() const override;
      int GetSize(int tome) const override;
      int GetSize() const override;
      int GetObjectCount() const override;
      int GetGateCount() const override;
      int GetGateStateSize() const override;
      int FindGateIndex(uint id) const override;
      uint GetOcclusionId(int index) const override;
      int GetOcclusionIds(int object, TIdVector& ids) const override;
      uchar* GetImplPtr() const;

    private:
      uchar* mImpl;
    };

    CStreamQueryDataBuilder();
    ~CStreamQueryDataBuilder() override;
    EResult Update(ESceneQueryUsage usage, CQueryDataState& state, const COcclusionData& data) override;
    rstl::rc_ptr< COcclusionQueryData > GetData() const override;
    bool IsQueryDataValid() const;
    void BuildQueryData(CQueryDataState& state, const rstl::rc_ptr< CCachedQueryData >& cache);

  private:
    rstl::rc_ptr< CStreamQueryData > mData;
    EStreamQueryDataCode mCode;
    EResult mResult;
    CCachedQueryData::TImplPtrs mImplPtrs;
  };

  class CDefaultStateController : public CQueryDataState {
  public:
    CDefaultStateController();
    void AppendArea(ESceneQueryUsage usage, uchar area, const COcclusionData& data) override;
    bool RemoveArea(ESceneQueryUsage usage, uchar area, const COcclusionData& data) override;
  };

  CQueryDataManager();

  bool IsBuilderValid() const;
  bool IsValid() const;
  bool IsDataValid(EQueryData data) const;
  bool HasUpdates() const;
  bool IsDataDirty(EQueryData data) const;
  void NewResource(ESceneQueryUsage usage, uchar area, const CObjectId& id, const COcclusionData& data);
  void AppendArea(uchar area, const COcclusionData& data);
  bool RemoveArea(uchar area, const COcclusionData& data, COcclusionNodeDataCollection& nodeData);
  void Invalidate();
  TQueryDataMask UpdateData(const COcclusionData& data, COcclusionNodeDataCollection& nodeData);
  TQueryDataMask Update(const COcclusionData& data, COcclusionNodeDataCollection& nodeData);
  void PostLoadAreaUpdate(uchar area);
  void RegisterGate(uint id, bool open);
  void UpdateGateState(uint id, bool open);
  rstl::rc_ptr< COcclusionQueryData > GetQueryData() const;
  rstl::rc_ptr< CMetaData > GetMetaData() const;
  rstl::rc_ptr< CCachedGateData > GetGateData() const;
  const TBits& GetAreaMask() const;

private:
  void UpdateQueryData(COcclusionNodeDataCollection& nodeData);
  void UpdateMetaData(const COcclusionData& data, COcclusionNodeDataCollection& nodeData);
  void UpdateGateData(COcclusionNodeDataCollection& nodeData);

  ESceneQueryUsage mUsage;
  rstl::ncrc_ptr< IQueryDataBuilder > mBuilder;
  rstl::ncrc_ptr< CQueryDataState > mState;
  CQueryGateState mGateState;
  rstl::rc_ptr< COcclusionQueryData > mQueryData;
  rstl::rc_ptr< CMetaData > mMetaData;
  rstl::rc_ptr< CCachedGateData > mGateData;
  TQueryDataMask mDirty;
  TQueryDataMask mValid;
};
CHECK_SIZEOF(CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData, 0x28);
CHECK_SIZEOF(CQueryDataManager::CUniqueQueryDataBuilder, 0x20);
CHECK_SIZEOF(CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData, 0x28);
CHECK_SIZEOF(CQueryDataManager::CStreamQueryDataBuilder, 0x30);
CHECK_SIZEOF(CQueryDataManager::CDefaultStateController, 0xa8);
CHECK_SIZEOF(CQueryDataManager, 0xa0);

} // namespace NOcclusion
