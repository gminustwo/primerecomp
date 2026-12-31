#pragma once

#include "types.h"

class CActionStream;
class CChar;
class CDataStream;
class COutputStream;
struct SQueuedEvent;

namespace NFxOp {
enum EActionOpType : signed char { // the names are from the functions they stand for
  kAO_SignalParticle,
  kAO_SignalAudio,
  kAO_SignalUser,
  kAO_SignalScript,
  kAO_ParticleStop,
  kAO_AudioStop,
  kAO_SignalCompound,
  kAO_SignalConditional,
};
typedef const int (*FActionOp)(const CActionStream* action, CChar& chr, const SQueuedEvent& event); // guess
} // namespace NFxOp

// What an event does: a function and what it works on. The names of the fields are guesses.
class CActionStream {
public:
  CActionStream(NFxOp::EActionOpType type, int size);

  static CActionStream* New(NFxOp::EActionOpType type, int size);
  static CActionStream* Load(CDataStream& in);
  void ReadIntoMemory(CDataStream& in);
  void PutTo(COutputStream& out) const;

  inline int Run(CChar& chr, const SQueuedEvent& event) const { return mFunction(this, chr, event); }
  // It starts with the kind again; what it says is at an offset from there.
  template < typename T >
  inline T Get(int offset) const {
    T value;
    __builtin_memcpy(&value, GetData(offset), sizeof(T));
    return value;
  }
  inline const uchar* GetData(int offset) const { return reinterpret_cast< const uchar* >(this + 1) + offset; }
  inline uchar* GetData() { return reinterpret_cast< uchar* >(this + 1); }
  inline int GetKind() const { return *GetData(0); }
  inline NFxOp::FActionOp GetFunction() const { return mFunction; }
  inline int GetSize() const { return mSize; }

private:
  NFxOp::FActionOp mFunction;
  int mSize; // of what follows
};
CHECK_SIZEOF(CActionStream, 0x10);
