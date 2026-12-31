#pragma once

#include "Kyoto/Occlusion/CQueryDataState.hpp"
#include "rstl/rc_ptr.hpp"

namespace NOcclusion {
class CCachedQueryData;

// What the questions are asked of. This one, and the two made from it, have nothing.
class COcclusionQueryData {
public:
  COcclusionQueryData(const TDataVersion& version, const rstl::rc_ptr< CCachedQueryData >& cache);
  virtual ~COcclusionQueryData();
  virtual bool IsValid() const;
  virtual void InitializeQuery(uchar& query) const;
  virtual int SetPathQueryMemory(uchar& query, TDataStream& memory) const;
  virtual int GetTomeCount() const;
  virtual int GetSize(int tome) const;
  virtual int GetSize() const;
  virtual int GetObjectCount() const;
  virtual int GetGateCount() const;
  virtual int GetGateStateSize() const;
  virtual int FindGateIndex(uint id) const;
  virtual uint GetOcclusionId(int index) const;
  virtual int GetOcclusionIds(int object, TIdVector& ids) const;

  const TDataVersion& GetVersion() const;
  const rstl::rc_ptr< CCachedQueryData >& GetQueryDataCache() const;
  bool VersionChanged(const TDataVersion& version) const;

private:
  TDataVersion mVersion;
  rstl::rc_ptr< CCachedQueryData > mCache;
};
CHECK_SIZEOF(COcclusionQueryData, 0x20);

} // namespace NOcclusion
