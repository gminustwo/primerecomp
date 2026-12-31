#pragma once

#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameOptions;
class CInputStream;
class COutputStream;

// A saved game as the menus know it. The name of the field is a guess.
struct SSaveInfo {
  int mSlot;
};

// Reads and writes the file with the three saved games. The names of the fields are guesses.
class CSaveGameManager {
public:
  // The values are named after what GetStateName and GetErrorCodeName give.
  enum EState {
    kS_NotLoaded,
    kS_Loaded,
    kS_Saved,
    kS_WroteCopy,
    kS_FailedDeleteCorruptedFile,
    kS_FailedLoad,
    kS_FailedCreateInitial,
    kS_FailedWriteInitial,
    kS_FailedWriteCopy,
    kS_DeletingCorruptedFile,
    kS_Reading,
    kS_CreatingInitial,
    kS_FlushingInitial,
    kS_WritingCopy,
    kS_FlushingCopy,
    kS_Max
  };
  enum EErrorCode {
    kEC_NoError,
    kEC_InsufficientSpace,
    kEC_InsufficientNodes,
    kEC_NoFile,
    kEC_CorruptedFile,
    kEC_Max
  };
  enum EStoreSystemState { kSSS_No, kSSS_Yes };

  // What the file starts with.
  struct SFileHeader {
    SFileHeader(CInputStream& in);
    inline SFileHeader(uint checksum, uint size) : mChecksum(checksum), mSize(size) {}
    inline void PutTo(COutputStream& out) const { // the name is a guess
      out.WriteUint32(mChecksum);
      out.WriteUint32(mSize);
    }

    uint mChecksum; // of all that follows
    uint mSize;
  };

  // The version and the region; both were the same in the oldest files.
  typedef rstl::pair< uint, uint > TSignature;

  struct SSaveGameHeader {
    inline SSaveGameHeader() : mSlot(0) {}
    SSaveGameHeader(const TSignature& signature, int slot);
    SSaveGameHeader(CInputStream& in);
    void PutTo(COutputStream& out) const;

    TSignature mSignature;
    int mSlot;
    rstl::reserved_vector< bool, 3 > mSlotsUsed;
  };

  // One saved game, as it is in the file and as the state that belongs to it.
  class CSaveGameSlot {
  public:
    static const int skBufferSize = 0xffa81;
    typedef rstl::reserved_vector< uchar, skBufferSize > TBuffer;

    CSaveGameSlot(const rstl::ncrc_ptr< CUniverseInfo >& info);
    CSaveGameSlot(CInputStream& in, const rstl::ncrc_ptr< CUniverseInfo >& info, uint version,
                  const rstl::ncrc_ptr< CGameOptions >& options);

    void PutTo(COutputStream& out) const;
    void FlushGameState() const;
    void CopyToGameState(const rstl::ncrc_ptr< CUniverseInfo >& info, rstl::auto_ptr< CGameState >& state);
    void CopyToExternalBuffer(TBuffer& buffer, uint& version) const;
    void CopyFromGameState(const CGameState& state);
    void CopyStateForGameCompletion(const CGameState& state);

    inline CGameState* GetGameState() const { return mGameState.get(); }
    inline uint GetVersion() const { return mVersion; }
    inline TBuffer& Buffer() { return mBuffer; } // the name is a guess

  private:
    // The names are guesses.
    static inline uint ClearBuffer(TBuffer& buffer);
    inline void WriteGameState(const CGameState& state) const;

    mutable TBuffer mBuffer;
    mutable uint mSize; // how much of it is used
    rstl::auto_ptr< CGameState > mGameState;
    mutable uint mVersion;

    friend struct SSaveGameLayout;
  };

  CSaveGameManager();
  CSaveGameManager(const CGameState& state);
  ~CSaveGameManager();

  static uint GetDevVersion();
  static const char* GetStateName(EState state);
  static const char* GetErrorCodeName(EErrorCode code);
  static bool CanOpenFromState(EState state);
  static bool CanCreateInitialFromState(EState state);
  static bool CanSaveFromState(EState state);
  static bool IsFailedState(EState state);
  static bool IsFailedReadState(EState state);
  static bool IsFailedWriteState(EState state);
  static bool IsAsyncState(EState state);
  static bool IsAsyncReadingState(EState state);
  static bool IsAsyncWritingState(EState state);
  static bool GetResetAllowed(); // not while something is being read or written
  static bool GetSingletonAllocated();

  void Update(float dt);
  void TryOpenExisting();
  void TryDeleteCorruptedFile();
  void TryCreateInitial(const CGameState& state);
  void TrySave(const CGameState& state);
  void TrySaveExisting(const CGameState& state); // the settings stay as they are in the file
  void ResumeAfterSave();

  void EraseSlot(int slot);
  void CopySlot(int from, int to);
  void CopyToGameState(int slot, rstl::auto_ptr< CGameState >& state);
  void CopyFromGameState(CGameState& state, int slot, EStoreSystemState storeSystemState);
  void UpdateGameOptionsFromCache(rstl::ncrc_ptr< CGameOptions >& options);
  void CopyFrontEndSettingsFromSystemState(const CGameState* state);

  int GetMostRecentSaveSlot() const;
  int GetFirstValidSlot() const; // -1 without one
  bool GetSlotOccupied(int slot) const;
  const CGameState* GetSaveGameState(int slot) const;
  CGameState* SaveGameState(int slot) const;

  inline EState GetState() const { return mState; }
  inline EErrorCode GetErrorCode() const { return mErrorCode; }
  inline int GetCurrentSlot() const { return mCurrentSlot; }
  inline uint GetGameOptionsChecksum() const { return mGameOptionsChecksum; }

  static const int skGameOptionsSize = 0x1000;
  typedef rstl::reserved_vector< uchar, skGameOptionsSize > TGameOptionsBuffer;
  static void CacheGameOptionsToBuffer(const rstl::ncrc_ptr< CGameOptions >& options, TGameOptionsBuffer& buffer,
                                       uint& checksum);

private:
  static const int skSystemStateSize = 0x60;
  static const int skNumSlots = 3;
  static inline const TSignature& GetSignature(); // the name is a guess

  void HandleCreatingInitialResult(NGameFile::EResult result);
  void HandleFlushingInitialResult(NGameFile::EResult result);
  void HandleReadingResult(NGameFile::EResult result);
  void HandleWritingCopyResult(NGameFile::EResult result);
  void HandleFlushingCopyResult(NGameFile::EResult result);
  void HandleDeletingCorruptedFileResult(NGameFile::EResult result);
  void HandleGeneralResult(NGameFile::EResult result, EState failedState);
  void HandleInitialResult(NGameFile::EResult result, EState state, EState failedState);
  void HandleCopyResult(NGameFile::EResult result, EState state, EState failedState);
  void OnSaveComplete();
  void TryRead();
  void ReadSelfFromInputFileBuffer();
  void StartSaveOperation(const CGameState& state, EState saveState, EStoreSystemState storeSystemState);
  void WriteSelfToOutputFileBuffer(const CGameState& state, EStoreSystemState storeSystemState);
  // The names are guesses.
  inline void SetError(EState state, EErrorCode code) {
    mState = state;
    mErrorCode = code;
  }
  inline void GrowFileBuffer(size_t size); // with zeros
  inline void StartRequest(rstl::ncrc_ptr< CFileSystemRequest >&& request);

  static int sRegion; // 0 is Japan

  EState mState;
  EErrorCode mErrorCode;
  rstl::reserved_vector< uchar, skSystemStateSize > mSystemState;
  TGameOptionsBuffer mGameOptions;
  uint mGameOptionsChecksum;
  rstl::reserved_vector< rstl::auto_ptr< CSaveGameSlot >, skNumSlots > mSlots;
  SSaveGameHeader mHeader; // of what was read
  int mCurrentSlot;
  rstl::vector< uchar, rstl::tracked_allocator< IAllocator::ECategory(0), IAllocator::kHI_None, 8 > > mFileBuffer;
  uint mFileSize; // what was written of it
  rstl::ncrc_ptr< CUniverseInfo > mUniverseInfo;
  rstl::single_ptr< CGameFile > mFile;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  rstl::string mPath;
  float mRequestTime;
  bool mRequestStarted; // writing takes a while at least, so that the message can be read

  friend struct SSaveGameLayout;
};

struct SSaveGameLayout {
  CHECK_OFFSETOF(CSaveGameManager::CSaveGameSlot, mSize, 0xffa88);
  CHECK_OFFSETOF(CSaveGameManager::CSaveGameSlot, mVersion, 0xffaa0);
  CHECK_OFFSETOF(CSaveGameManager, mGameOptions, 0x6c);
  CHECK_OFFSETOF(CSaveGameManager, mSlots, 0x1078);
  CHECK_OFFSETOF(CSaveGameManager, mCurrentSlot, 0x10c4);
  CHECK_OFFSETOF(CSaveGameManager, mUniverseInfo, 0x10e0);
  CHECK_OFFSETOF(CSaveGameManager, mPath, 0x1108);
};
CHECK_SIZEOF(CSaveGameManager::SSaveGameHeader, 0x14);
CHECK_SIZEOF(CSaveGameManager::CSaveGameSlot, 0xffaa8);
CHECK_SIZEOF(CSaveGameManager, 0x1128);
