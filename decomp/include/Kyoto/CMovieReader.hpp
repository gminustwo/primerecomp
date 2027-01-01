#pragma once

#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CObjectId;

// Reads a movie, from a resource or a file of its own. The names of the fields are guesses.
class CMovieReader {
public:
  CMovieReader(const CObjectId& id, int storeId);
  explicit CMovieReader(const rstl::string& name);

  ulong GetFileSize() const;
  ulong Read(void* to, ulong size, ulong offset);

  inline IResourceReader* GetReader() const { return mReader.get(); }
  inline ulong GetOffset() const { return mOffset; }

private:
  // A guess: the game has no name for its constructor, which finds the resource. Null when there is none.
  class CReaderPtr : public rstl::single_ptr< IResourceReader > {
  public:
    CReaderPtr(const CObjectId& id, int storeId);
    inline explicit CReaderPtr(IResourceReader* reader) : rstl::single_ptr< IResourceReader >(reader) {}
  };

  CReaderPtr mReader;
  ulong mOffset; // of the movie in the resource, after its header
};
CHECK_SIZEOF(CMovieReader, 0x10);

// The same with a ring of chunks that are read ahead.
class CMovieReaderAsync {
public:
  CMovieReaderAsync(const CObjectId& id, int storeId, int chunkCount, ulong chunkSize, int oldChunks, IAllocator::EHint hint);
  CMovieReaderAsync(const rstl::string& name, int chunkCount, ulong chunkSize, int oldChunks, IAllocator::EHint hint);

  ulong GetFileSize() const;
  void Read(void* to, ulong size, ulong offset);

private:
  // Where a place in the file is; the names are guesses.
  enum ESeek { kS_Available, kS_Requested, kS_Outside };

  void RefillAllChunks(ulong offset);
  void RequestFillUnusedChunk(int chunk, ulong offset);
  void RefillOldChunks();
  int GetCurrentReadChunkDelta() const;
  ESeek SeekAvailable(ulong offset);
  void UpdateAvailable();
  // How much it was.
  ulong ReadAvailable(void* to, ulong size);

  CMovieReader mReader;
  int mChunkCount;
  ulong mChunkSize;
  int mOldChunks; // that many before the one being read stay
  int mAvailable; // from the first chunk on
  int mRequested; // after those
  int mFirstChunk;
  ulong mFirstOffset; // where the first chunk is in the file
  int mReadChunk;
  ulong mReadOffset; // in that chunk
  rstl::auto_ptr< uchar > mBuffer;
  rstl::vector< rstl::ncrc_ptr< CFileSystemRequest > > mRequests;
};
CHECK_SIZEOF(CMovieReaderAsync, 0x68);
