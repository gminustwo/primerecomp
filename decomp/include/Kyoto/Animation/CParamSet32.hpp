#pragma once

#include "types.h"

class CChar;
class CDataStream;
class COutputStream;

// Which of several things to take, by the values that some of a character's nodes have. The names of the fields are
// guesses.
class CParamSet32 {
public:
  CParamSet32(int nodeCount, int resultCount, int resultSize);
  static CParamSet32* New(int nodeCount, int resultCount, int resultSize);
  static CParamSet32* Load(CDataStream& in);
  void ReadIntoMemory(CDataStream& in);
  void PutTo(COutputStream& out) const;

  int GetResultIdx(const CChar& chr) const; // -1: none fits

private:
  // The first one whose values are all there counts. The next one follows its values.
#pragma pack(push, 2)
  struct SResult {
    ushort mValueCount;
    ushort mValueNodes; // three bits for each, the first one lowest
    short mResult;
    uint mValues[1]; // as many as there are

    inline const SResult* GetNext() const {
      return reinterpret_cast< const SResult* >(mValues + mValueCount);
    }
  };
#pragma pack(pop)

  inline const SResult* GetResults() const { return reinterpret_cast< const SResult* >(mNodes + mNodeCount); }
  inline uchar* GetResults() { return reinterpret_cast< uchar* >(mNodes + mNodeCount); }

  int mNodeCount : 4;
  int mResultSize : 28; // of all results, in bytes
  int mResultCount;
  uint mNodes[1]; // as many as there are, then the results
};
CHECK_SIZEOF(CParamSet32, 0xc);
