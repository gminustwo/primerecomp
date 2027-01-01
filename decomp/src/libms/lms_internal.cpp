#include "libms/libms.h"

void LMSi_AnalyzeMessageHeader(LMS_Message* message) {
  message->mEncoding = LMS_Encoding(message->mData[0xc]);
  message->mNumBlocks = *reinterpret_cast< const ushort* >(message->mData + 0xe);
  if (message->mNumBlocks != 0) {
    message->mBlocks = static_cast< LMS_BlockInfo* >(LMSi_Malloc(message->mNumBlocks * sizeof(LMS_BlockInfo)));
  } else {
    message->mBlocks = nullptr;
  }
  message->mFileSize = *reinterpret_cast< const uint* >(message->mData + 0x12);
}

// Each block starts at a multiple of 16.
void LMSi_AnalyzeMessageBlocks(LMS_Message* message) {
  ulong at = 0x20;
  for (int i = 0; i < message->mNumBlocks; ++i) {
    LMS_BlockInfo& block = message->mBlocks[i];
    block.mData = message->mData + at + 0x10;
    block.mType[0] = message->mData[at];
    block.mType[1] = message->mData[at + 1];
    block.mType[2] = message->mData[at + 2];
    block.mType[3] = message->mData[at + 3];
    block.mSize = *reinterpret_cast< const uint* >(message->mData + at + 4);
    block.x10_ = *reinterpret_cast< const ushort* >(message->mData + at + 8);
    at = (at + block.mSize + 0x1f) & ~0xful;
  }
}

// Neither the name at the file's start nor the version is looked at.
void LMSi_AnalyzeMessageBinary(LMS_Message* message, const char* magic, int version) {
  LMSi_AnalyzeMessageHeader(message);
  LMSi_AnalyzeMessageBlocks(message);
}

int LMSi_SearchBlockByName(const LMS_Message* message, const char* type) {
  for (int i = 0; i < message->mNumBlocks; ++i) {
    if (LMSi_MemCmp(message->mBlocks[i].mType, type, 4)) {
      return i;
    }
  }
  return -1;
}

LMS_BlockInfo* LMSi_GetBlockInfoByName(const LMS_Message* message, const char* type) {
  for (int i = 0; i < message->mNumBlocks; ++i) {
    if (LMSi_MemCmp(message->mBlocks[i].mType, type, 4)) {
      return &message->mBlocks[i];
    }
  }
  return nullptr;
}

uint LMSi_GetHashTableIndexFromLabel(const char* label, uint count) {
  uint hash = 0;
  while (*label != '\0') {
    hash = hash * 0x492 + static_cast< uchar >(*label);
    ++label;
  }
  return hash % count;
}
