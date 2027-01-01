#include "MetroidPrime/CSaveGameManager.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/CMemoryOutStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "MetroidPrime/Player/CGameOptions.hpp"

#define NEW new ("NA", nullptr)

static const uint skDevVersion = 28;
// Files of an older version hold each slot's whole buffer.
static const uint skFirstVersionOfStateOnly = 27;
static const int skFileBufferSize = 0x300000;
static const uint skFileHeaderSize = sizeof(CSaveGameManager::SFileHeader);
static const float skMinWriteTime = 0.8f;

int CSaveGameManager::sRegion = 1;

static const char* const skStateNames[CSaveGameManager::kS_Max] = {
    "NotLoaded",
    "Loaded",
    "Saved",
    "WroteCopy",
    "FailedDeleteCorruptedFile",
    "FailedLoad",
    "FailedCreateInitial",
    "FailedWriteInitial",
    "FailedWriteCopy",
    "DeletingCorruptedFile",
    "Reading",
    "CreatingInitial",
    "FlushingInitial",
    "WritingCopy",
    "FlushingCopy",
};
static const char* const skErrorCodeNames[CSaveGameManager::kEC_Max] = {
    "NoError", "InsufficientSpace", "InsufficientNodes", "NoFile", "CorruptedFile",
};

static CSaveGameManager* sInstance;

inline const CSaveGameManager::TSignature& CSaveGameManager::GetSignature() {
  static TSignature sSignature(uint(-1), uint(-1));
  if (sSignature.first == uint(-1)) {
    sSignature.first = GetDevVersion();
    sSignature.second = sRegion == 0 ? 'JAP.' : 'USE5';
  }
  return sSignature;
}

uint CSaveGameManager::GetDevVersion() { return skDevVersion; }

const char* CSaveGameManager::GetStateName(EState state) { return skStateNames[state]; }

const char* CSaveGameManager::GetErrorCodeName(EErrorCode code) { return skErrorCodeNames[code]; }

bool CSaveGameManager::CanOpenFromState(EState state) {
  switch (state) {
  case kS_NotLoaded:
  case kS_FailedLoad:
  case kS_FailedCreateInitial:
  case kS_FailedWriteInitial:
    return true;
  default:
    return false;
  }
}

bool CSaveGameManager::CanCreateInitialFromState(EState state) {
  return state >= kS_FailedLoad && state <= kS_FailedWriteInitial;
}

bool CSaveGameManager::CanSaveFromState(EState state) { return state == kS_Loaded || state == kS_FailedWriteCopy; }

bool CSaveGameManager::IsFailedState(EState state) {
  return state >= kS_FailedDeleteCorruptedFile && state <= kS_FailedWriteCopy;
}

bool CSaveGameManager::IsFailedReadState(EState state) {
  return state == kS_FailedDeleteCorruptedFile || state == kS_FailedLoad;
}

bool CSaveGameManager::IsFailedWriteState(EState state) {
  return state >= kS_FailedCreateInitial && state <= kS_FailedWriteCopy;
}

bool CSaveGameManager::IsAsyncState(EState state) {
  return state >= kS_DeletingCorruptedFile && state <= kS_FlushingCopy;
}

bool CSaveGameManager::IsAsyncReadingState(EState state) { return state == kS_Reading; }

bool CSaveGameManager::IsAsyncWritingState(EState state) {
  switch (state) {
  case kS_DeletingCorruptedFile:
  case kS_CreatingInitial:
  case kS_FlushingInitial:
  case kS_WritingCopy:
  case kS_FlushingCopy:
    return true;
  default:
    return false;
  }
}

inline void CSaveGameManager::GrowFileBuffer(size_t size) {
  const size_t had = size_t(long(mFileBuffer.size()));
  if (size > had) {
    mFileBuffer.resize_uninitialized(size);
    __builtin_memset(mFileBuffer.data() + had, 0, size - had);
  }
}

CSaveGameManager::CSaveGameManager(const CGameState& state)
: mState(kS_NotLoaded)
, mErrorCode(kEC_NoError)
, mSystemState(skSystemStateSize)
, mGameOptions(skGameOptionsSize)
, mGameOptionsChecksum(0)
, mSlots(skNumSlots, rstl::auto_ptr< CSaveGameSlot >())
, mCurrentSlot(state.GetSystemState().GetCurrentSaveGameSlot())
, mFileSize(0)
, mUniverseInfo(state.GetUniverseInfo())
, mPath(rstl::string_l("save:save.bin"))
, mRequestTime(0.f)
, mRequestStarted(false) {
  sInstance = this;
  GrowFileBuffer(skFileBufferSize);
  {
    CMemoryOutStream out(mSystemState.data(), skSystemStateSize, CMemoryOutStream::kOS_NotOwned);
    COutputBitStream bits(out);
    state.GetSystemState().PutTo(bits);
  }
  CacheGameOptionsToBuffer(state.GetGameOptionsPtr(), mGameOptions, mGameOptionsChecksum);
}

void CSaveGameManager::CacheGameOptionsToBuffer(const rstl::ncrc_ptr< CGameOptions >& options,
                                                TGameOptionsBuffer& buffer, uint& checksum) {
  if (options.get() == nullptr) {
    return;
  }
  const uint size = (options->CalculateTotalBitsToWrite() + 7) / 8;
  CMemoryOutStream out(buffer.data(), size, CMemoryOutStream::kOS_NotOwned);
  COutputBitStream bits(out);
  options->PutTo(bits);
  bits.Flush();
  checksum = CCRC32::Calculate(buffer.data(), size, uint(-1));
}

CSaveGameManager::CSaveGameManager()
: mState(kS_NotLoaded)
, mErrorCode(kEC_NoError)
, mSystemState(skSystemStateSize)
, mGameOptions(skGameOptionsSize)
, mGameOptionsChecksum(0)
, mSlots(skNumSlots, rstl::auto_ptr< CSaveGameSlot >())
, mCurrentSlot(0)
, mFileSize(0)
, mUniverseInfo(rstl::make_ncrc_ptr< CUniverseInfo >())
, mPath(rstl::string_l("save:save.bin"))
, mRequestTime(0.f)
, mRequestStarted(false) {
  sInstance = this;
  GrowFileBuffer(skFileBufferSize);
}

CSaveGameManager::~CSaveGameManager() { sInstance = nullptr; }

inline void CSaveGameManager::StartRequest(rstl::ncrc_ptr< CFileSystemRequest >&& request) {
  mRequest = static_cast< rstl::ncrc_ptr< CFileSystemRequest >&& >(request);
  mRequestTime = 0.f;
  mRequestStarted = true;
}

void CSaveGameManager::Update(float dt) {
  mRequestTime += dt;
  if (!IsAsyncState(mState)) {
    return;
  }
  const bool wait = IsAsyncWritingState(mState) && mRequestStarted && !(mRequestTime >= skMinWriteTime);
  if (mRequest.get() == nullptr || !mRequest->IsComplete() || wait) {
    return;
  }

  const NGameFile::EResult result = mRequest->GetResult();
  mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
  mRequestStarted = false;
  switch (mState) {
  case kS_DeletingCorruptedFile:
    HandleDeletingCorruptedFileResult(result);
    break;
  case kS_Reading:
    HandleReadingResult(result);
    break;
  case kS_CreatingInitial:
    HandleCreatingInitialResult(result);
    break;
  case kS_FlushingInitial:
    HandleFlushingInitialResult(result);
    break;
  case kS_WritingCopy:
    HandleWritingCopyResult(result);
    break;
  case kS_FlushingCopy:
    HandleFlushingCopyResult(result);
    break;
  default:
    break;
  }
}

void CSaveGameManager::HandleCreatingInitialResult(NGameFile::EResult result) {
  mFile.reset();
  HandleInitialResult(result, kS_FlushingInitial, kS_FailedCreateInitial);
  if (mState == kS_FlushingInitial) {
    StartRequest(CGameFile::AsyncFlushSaveData_NFS(mPath));
  }
}

void CSaveGameManager::HandleFlushingInitialResult(NGameFile::EResult result) {
  HandleInitialResult(result == NGameFile::kR_NotImplemented ? NGameFile::kR_Success : result, kS_Loaded,
                      kS_FailedCreateInitial);
}

void CSaveGameManager::HandleReadingResult(NGameFile::EResult result) {
  mFile.reset();
  if (result != NGameFile::kR_Success) {
    HandleGeneralResult(result, kS_FailedLoad);
    return;
  }

  mState = kS_Loaded;
  const uchar* const data = mFileBuffer.data();
  uint region;
  uint expectedRegion;
  {
    CMemoryInStream in(data, sizeof(SFileHeader) + sizeof(SSaveGameHeader));
    const SFileHeader fileHeader(in);
    if (fileHeader.mSize > skFileBufferSize - skFileHeaderSize ||
        CCRC32::Calculate(data + skFileHeaderSize, fileHeader.mSize, uint(-1)) != fileHeader.mChecksum) {
      SetError(kS_FailedLoad, kEC_CorruptedFile);
      return;
    }
    expectedRegion = GetSignature().second;
    const SSaveGameHeader header(in);
    region = header.mSignature.second;
  }
  if (region != expectedRegion) {
    SetError(kS_FailedLoad, kEC_CorruptedFile);
    return;
  }
  ReadSelfFromInputFileBuffer();
}

void CSaveGameManager::HandleWritingCopyResult(NGameFile::EResult result) {
  mFile.reset();
  HandleCopyResult(result, kS_FlushingCopy, kS_FailedWriteCopy);
  if (mState == kS_FlushingCopy) {
    StartRequest(CGameFile::AsyncFlushSaveData_NFS(mPath));
  }
}

void CSaveGameManager::HandleFlushingCopyResult(NGameFile::EResult result) {
  HandleCopyResult(result == NGameFile::kR_NotImplemented ? NGameFile::kR_Success : result, kS_Saved,
                   kS_FailedWriteCopy);
  if (mState == kS_Saved) {
    OnSaveComplete();
  }
}

void CSaveGameManager::HandleDeletingCorruptedFileResult(NGameFile::EResult result) {
  mFile.reset();
  if (result == NGameFile::kR_Success) {
    mState = kS_NotLoaded;
    TryOpenExisting();
  } else {
    HandleGeneralResult(result, kS_FailedDeleteCorruptedFile);
  }
}

void CSaveGameManager::HandleGeneralResult(NGameFile::EResult result, EState failedState) {
  mFile.reset();
  if (result == NGameFile::kR_NotFound) {
    SetError(failedState, kEC_NoFile);
  } else if (result == NGameFile::kR_Invalid) {
    SetError(failedState, kEC_CorruptedFile);
  } else {
    mState = failedState;
  }
}

void CSaveGameManager::ReadSelfFromInputFileBuffer() {
  CMemoryInStream in(mFileBuffer.data(), skFileBufferSize);
  { const SFileHeader fileHeader(in); }
  mHeader = SSaveGameHeader(in);
  mCurrentSlot = mHeader.mSlot;
  const uint version = mHeader.mSignature.first == mHeader.mSignature.second ? 0 : mHeader.mSignature.first;

  rstl::ncrc_ptr< CGameOptions > options = rstl::make_ncrc_ptr< CGameOptions >();
  in.Get(mGameOptions.data(), skGameOptionsSize, CInputStream::kRA_Advance);
  UpdateGameOptionsFromCache(options);
  mGameOptionsChecksum =
      CCRC32::Calculate(mGameOptions.data(), (options->CalculateTotalBitsToWrite() + 7) / 8, uint(-1));
  in.Get(mSystemState.data(), skSystemStateSize, CInputStream::kRA_Advance);
  for (int i = 0; i < skNumSlots; ++i) {
    if (mHeader.mSlotsUsed[i]) {
      mSlots[i] = rstl::auto_ptr< CSaveGameSlot >(NEW CSaveGameSlot(in, mUniverseInfo, version, options));
    } else {
      mSlots[i] = rstl::auto_ptr< CSaveGameSlot >();
    }
  }
}

void CSaveGameManager::TryOpenExisting() {
  mErrorCode = kEC_NoError;
  mFile.reset();
  if (CFileBasics::FileExists(CFileBasics::GetGameFSPath(mPath))) {
    TryRead();
  } else {
    SetError(kS_FailedLoad, kEC_NoFile);
  }
}

void CSaveGameManager::HandleInitialResult(NGameFile::EResult result, EState state, EState failedState) {
  switch (int(result)) {
  case NGameFile::kR_NoSpace:
  case NGameFile::kR_NoMemory:
  case 7:
    SetError(failedState, kEC_InsufficientSpace);
    break;
  case NGameFile::kR_Success:
    mState = state;
    break;
  default:
    HandleGeneralResult(result, failedState);
    break;
  }
}

void CSaveGameManager::HandleCopyResult(NGameFile::EResult result, EState state, EState failedState) {
  if (result == NGameFile::kR_Success) {
    mState = state;
  } else {
    HandleGeneralResult(result, failedState);
  }
}

void CSaveGameManager::OnSaveComplete() {}

void CSaveGameManager::TryRead() {
  SetError(kS_Reading, kEC_NoError);
  mFile.reset();
  mFile.reset(NEW CGameFile(mPath));
  const size_t size = mFile->GetFileSize();
  GrowFileBuffer(size);
  StartRequest(mFile->AsyncSaveSeekReadPrio(mFileBuffer.data(), size, IFileBase::kSO_Set, 0, NGameFile::kP_One,
                                            nullptr, nullptr));
}

void CSaveGameManager::TryDeleteCorruptedFile() {
  SetError(kS_DeletingCorruptedFile, kEC_NoError);
  mFile.reset();
  StartRequest(CGameFile::AsyncDeleteFile_NFS(mPath));
}

void CSaveGameManager::StartSaveOperation(const CGameState& state, EState saveState,
                                          EStoreSystemState storeSystemState) {
  const rstl::string path = CFileBasics::GetGameFSPath(mPath);
  if (CFileBasics::IsSafeToWrite(path)) {
    SetError(saveState, kEC_NoError);
    WriteSelfToOutputFileBuffer(state, storeSystemState);
    mFile.reset();
    mFile.reset(NEW CGameFile(path));
    StartRequest(mFile->AsyncSaveSeekWrite(mFileBuffer.data(), mFileSize, IFileBase::kSO_Set, 0));
  }
}

void CSaveGameManager::WriteSelfToOutputFileBuffer(const CGameState& state, EStoreSystemState storeSystemState) {
  if (storeSystemState == kSSS_Yes) {
    CacheGameOptionsToBuffer(state.GetGameOptionsPtr(), mGameOptions, mGameOptionsChecksum);
    CopyFrontEndSettingsFromSystemState(&state);
  }
  __builtin_memset(mFileBuffer.data(), 0, ulong(long(mFileBuffer.size())));

  uchar* const data = mFileBuffer.data() + skFileHeaderSize;
  mFileSize = skFileHeaderSize;
  {
    CMemoryOutStream out(data, uint(mFileBuffer.size()) - skFileHeaderSize, CMemoryOutStream::kOS_NotOwned);
    SSaveGameHeader header(GetSignature(), mCurrentSlot);
    for (int i = 0; i < skNumSlots; ++i) {
      header.mSlotsUsed[i] = GetSlotOccupied(i);
    }
    header.PutTo(out);
    out.Put(mGameOptions.data(), skGameOptionsSize);
    out.Put(mSystemState.data(), skSystemStateSize);
    for (rstl::auto_ptr< CSaveGameSlot >* it = mSlots.begin(); it != mSlots.end(); ++it) {
      if (it->get() != nullptr) {
        (*it)->PutTo(out);
      }
    }
    mFileSize += uint(out.GetWrittenBytes());
  }

  const uint checksum = CCRC32::Calculate(data, mFileSize, uint(-1));
  CMemoryOutStream out(mFileBuffer.data(), skFileHeaderSize, CMemoryOutStream::kOS_NotOwned);
  SFileHeader(checksum, mFileSize).PutTo(out);
}

void CSaveGameManager::TryCreateInitial(const CGameState& state) {
  const NGameFile::EResult result = NGameFile::EResult(CGameFile::GetSaveStatus());
  if (result != NGameFile::kR_Success) {
    SetError(kS_CreatingInitial, kEC_NoError);
    HandleCreatingInitialResult(result);
  } else {
    StartSaveOperation(state, kS_CreatingInitial, kSSS_Yes);
  }
}

void CSaveGameManager::TrySave(const CGameState& state) { StartSaveOperation(state, kS_WritingCopy, kSSS_Yes); }

void CSaveGameManager::TrySaveExisting(const CGameState& state) {
  StartSaveOperation(state, kS_WritingCopy, kSSS_No);
}

void CSaveGameManager::ResumeAfterSave() { mState = kS_Loaded; }

void CSaveGameManager::CopyFrontEndSettingsFromSystemState(const CGameState* state) {
  if (state == nullptr) {
    return;
  }
  CMemoryInStream in(mSystemState.data(), skSystemStateSize);
  CInputBitStream inBits(in);
  CSystemState systemState(inBits, skDevVersion);
  state->CopyOutSystemStateFrontEndSettings(systemState);
  mCurrentSlot = systemState.GetCurrentSaveGameSlot();

  CMemoryOutStream out(mSystemState.data(), skSystemStateSize, CMemoryOutStream::kOS_NotOwned);
  COutputBitStream outBits(out);
  systemState.PutTo(outBits);
}

void CSaveGameManager::SSaveGameHeader::PutTo(COutputStream& out) const {
  mSignature.PutTo(out);
  out.WriteInt32(mSlot);
  for (int i = 0; i < skNumSlots; ++i) {
    out.WriteBool(mSlotsUsed[i]);
  }
  out.WriteUint32('SAVH');
}

// All zeros, and nothing of it used.
inline uint CSaveGameManager::CSaveGameSlot::ClearBuffer(TBuffer& buffer) {
  buffer.resize_uninitialized(skBufferSize);
  __builtin_memset(buffer.data(), 0, skBufferSize);
  return 0;
}

inline void CSaveGameManager::CSaveGameSlot::WriteGameState(const CGameState& state) const {
  CMemoryOutStream out(mBuffer.data(), skBufferSize, CMemoryOutStream::kOS_NotOwned);
  COutputBitStream bits(out);
  state.PutTo(bits);
  mSize = uint(bits.Stream().GetWrittenBytes());
  mVersion = skDevVersion;
}

void CSaveGameManager::CSaveGameSlot::PutTo(COutputStream& out) const {
  FlushGameState();
  out.Put(mBuffer.data(), mSize);
}

CSaveGameManager::SFileHeader::SFileHeader(CInputStream& in) : mChecksum(in.ReadUint32()), mSize(in.ReadUint32()) {}

void CSaveGameManager::UpdateGameOptionsFromCache(rstl::ncrc_ptr< CGameOptions >& options) {
  CMemoryInStream in(mGameOptions.data(), skGameOptionsSize);
  CInputBitStream bits(in);
  options->UpdateValuesFromStream(bits);
}

void CSaveGameManager::EraseSlot(int slot) { mSlots[slot] = rstl::auto_ptr< CSaveGameSlot >(); }

void CSaveGameManager::CopySlot(int from, int to) {
  const rstl::auto_ptr< CSaveGameSlot >& source = mSlots[from];
  source->FlushGameState();
  CMemoryInStream in(source->Buffer().data(), CSaveGameSlot::skBufferSize);
  mSlots[to] = rstl::auto_ptr< CSaveGameSlot >(
      NEW CSaveGameSlot(in, mUniverseInfo, skDevVersion, source->GetGameState()->GetGameOptionsPtr()));
}

void CSaveGameManager::CopyToGameState(int slot, rstl::auto_ptr< CGameState >& state) {
  rstl::auto_ptr< CSaveGameSlot >& source = mSlots[slot];
  if (source.get() == nullptr) {
    source = rstl::auto_ptr< CSaveGameSlot >(NEW CSaveGameSlot(mUniverseInfo));
  }
  source->CopyToGameState(mUniverseInfo, state);
  source->CopyToExternalBuffer(state->QuickLoadBuffer(), state->QuickLoadVersion());
  {
    CMemoryInStream in(mSystemState.data(), skSystemStateSize);
    state->StreamInSystemState(in, source->GetVersion());
  }
  state->SetSaveSlot(slot);
}

void CSaveGameManager::CSaveGameSlot::CopyToGameState(const rstl::ncrc_ptr< CUniverseInfo >& info,
                                                      rstl::auto_ptr< CGameState >& state) {
  CMemoryInStream in(mBuffer.data(), skBufferSize);
  state = CGameState::StreamNewGameState(in, info, mVersion, mGameState->GetGameOptionsPtr());
}

void CSaveGameManager::CSaveGameSlot::CopyToExternalBuffer(TBuffer& buffer, uint& version) const {
  buffer = mBuffer;
  version = mVersion;
}

void CSaveGameManager::CopyFromGameState(CGameState& state, int slot, EStoreSystemState storeSystemState) {
  const bool completed = state.GetExtendedState() != nullptr ? state.GetExtendedState()->GetGameCompleted() : false;
  state.SystemState().SetCurrentSaveGameSlot(slot);
  rstl::auto_ptr< CSaveGameSlot >& target = mSlots[slot];
  if (completed || target.get() == nullptr) {
    target = rstl::auto_ptr< CSaveGameSlot >(NEW CSaveGameSlot(mUniverseInfo));
  }
  if (completed) {
    target->CopyStateForGameCompletion(state);
  } else {
    target->CopyFromGameState(state);
  }
  target->CopyToExternalBuffer(state.QuickLoadBuffer(), state.QuickLoadVersion());
  if (storeSystemState == kSSS_Yes) {
    CMemoryOutStream out(mSystemState.data(), skSystemStateSize, CMemoryOutStream::kOS_NotOwned);
    state.StreamOutSystemState(out);
  }
  mCurrentSlot = state.SystemState().GetCurrentSaveGameSlot();
}

// A new game that keeps what the finished one leaves.
void CSaveGameManager::CSaveGameSlot::CopyStateForGameCompletion(const CGameState& state) {
  mGameState->PreSave(state.GetSavePointId());
  mGameState->SetSkippableCinematics(state.GetSkippableCinematics());
  mGameState->SetTotalPlayTime(state.GetTotalPlayTime());
  mGameState->SetDifficulty(state.GetDifficulty());
  if (state.GetExtendedState() != nullptr && mGameState->ExtendedState() != nullptr) {
    CMemoryOutStream out(mBuffer.data(), skBufferSize, CMemoryOutStream::kOS_NotOwned);
    state.GetExtendedState()->StreamOutStateForGameCompletion(out);
    CMemoryInStream in(mBuffer.data(), skBufferSize);
    mGameState->ExtendedState()->StreamInStateForGameCompletion(in);
  }
}

void CSaveGameManager::CSaveGameSlot::CopyFromGameState(const CGameState& state) {
  WriteGameState(state);
  CMemoryInStream in(mBuffer.data(), skBufferSize);
  mGameState = CGameState::StreamNewGameState(in, state.GetUniverseInfo(), mVersion, state.GetGameOptionsPtr());
}

int CSaveGameManager::GetMostRecentSaveSlot() const {
  CMemoryInStream in(mSystemState.data(), skSystemStateSize);
  CInputBitStream bits(in);
  return CSystemState(bits, skDevVersion).GetCurrentSaveGameSlot();
}

CSaveGameManager::SSaveGameHeader::SSaveGameHeader(const TSignature& signature, int slot)
: mSignature(signature), mSlot(slot), mSlotsUsed(skNumSlots, false) {}

CSaveGameManager::SSaveGameHeader::SSaveGameHeader(CInputStream& in)
: mSignature(in), mSlot(in.ReadInt32()), mSlotsUsed(skNumSlots, false) {
  for (int i = 0; i < skNumSlots; ++i) {
    mSlotsUsed[i] = in.ReadBool();
  }
  in.ReadUint32(); // SAVH
}

CSaveGameManager::CSaveGameSlot::CSaveGameSlot(const rstl::ncrc_ptr< CUniverseInfo >& info)
: mSize(ClearBuffer(mBuffer))
, mGameState(CGameState::CreateNewGameState(info, CGameState::SInitialState(info->GetStartArea())))
, mVersion(skDevVersion) {
  FlushGameState();
}

void CSaveGameManager::CSaveGameSlot::FlushGameState() const {
  if (mGameState.get() != nullptr) {
    WriteGameState(*mGameState);
  }
}

CSaveGameManager::CSaveGameSlot::CSaveGameSlot(CInputStream& in, const rstl::ncrc_ptr< CUniverseInfo >& info,
                                               uint version, const rstl::ncrc_ptr< CGameOptions >& options)
: mSize(ClearBuffer(mBuffer))
, mGameState(version >= skFirstVersionOfStateOnly ? CGameState::StreamNewGameState(in, info, version, options)
                                                  : rstl::auto_ptr< CGameState >())
, mVersion(version) {
  if (version < skFirstVersionOfStateOnly) {
    const size_t start = in.GetReadPosition();
    mGameState = CGameState::StreamNewGameState(in, info, version, options);
    const uint read = uint(in.GetReadPosition()) - uint(start);
    in.Get(mBuffer.data() + read, skBufferSize - ulong(read), CInputStream::kRA_Advance);
  }
  FlushGameState();
}

const CGameState* CSaveGameManager::GetSaveGameState(int slot) const {
  return mSlots[slot].get() != nullptr ? mSlots[slot]->GetGameState() : nullptr;
}

CGameState* CSaveGameManager::SaveGameState(int slot) const {
  return mSlots[slot].get() != nullptr ? mSlots[slot]->GetGameState() : nullptr;
}

bool CSaveGameManager::GetSlotOccupied(int slot) const { return mSlots[slot].get() != nullptr; }

int CSaveGameManager::GetFirstValidSlot() const {
  for (int i = 0; i < mSlots.size(); ++i) {
    if (mSlots[i].get() != nullptr) {
      return i;
    }
  }
  return -1;
}

bool CSaveGameManager::GetResetAllowed() { return sInstance == nullptr || !IsAsyncState(sInstance->mState); }

bool CSaveGameManager::GetSingletonAllocated() { return sInstance != nullptr; }
