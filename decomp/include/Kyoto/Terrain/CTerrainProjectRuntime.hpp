#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Terrain/CTerrainRuntimeDescription.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class IObjectStore;

// A tile to be read. The names of the fields are guesses.
struct STerrainLoadRequest {
  STerrainLoadRequest(int level, const CVector2i& bufferTile, const CVector2i& tile);
  STerrainLoadRequest();

  int mLevel;
  CVector2i mBufferTile; // where it goes
  CVector2i mTile;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  bool mHasData; // false where the terrain has no such tile
};
CHECK_SIZEOF(STerrainLoadRequest, 0x30);

// All are of one level.
class CTerrainLODLoadRequests {
public:
  CTerrainLODLoadRequests();

  void Initialize(int maxRequests);
  void QueueLoadRequest(const STerrainLoadRequest& request);
  void ClearLoadRequests();
  bool HasLoadRequests() const;
  bool LoadRequestsComplete() const;
  rstl::vector< STerrainLoadRequest >& LoadRequests();

private:
  int mLevel;
  rstl::vector< STerrainLoadRequest > mRequests;
};
CHECK_SIZEOF(CTerrainLODLoadRequests, 0x18);

// Reads a terrain's tiles, those of one level at a time.
class CTerrainProjectRuntime {
public:
  // What was read last.
  class CLODDataStream {
  public:
    CLODDataStream();

    void InitBuffer(int size);
    void Reset();
    // These go on by so many bytes first.
    uchar* WritePtr(int size);
    const uchar* GetReadPtr(int size);

  private:
    rstl::single_ptr< uchar > mData;
    int mPosition;
  };

  CTerrainProjectRuntime(IObjectStore& store, const CObjectTag& tag);
  ~CTerrainProjectRuntime();

  const CTerrainProjectMetaData& GetMetaData() const;
  void QueueLoadRequest(const STerrainLoadRequest& request);
  void SubmitLoadRequests(int level);
  // Waits for them if it has to.
  bool LoadRequestsComplete(int level, bool wait);
  const NTerrainFormat::STerrainChannelDescription& GetChannelDescription(NTerrainFormat::ETerrainChannelID id) const;
  const STerrainLODStream& GetLODStream(uint level) const;
  CTerrainLODLoadRequests& LoadRequests();
  const uchar* GetReadPtr(int size);

private:
  CTerrainLODLoadRequests mRequests;
  TLockedToken< CTerrainRuntimeDescription > mDescription;
  rstl::vector< STerrainLODStream > mLODStreams;
  CObjectTag mTag;
  CLODDataStream mStream;
};
CHECK_SIZEOF(CTerrainProjectRuntime, 0x80);
