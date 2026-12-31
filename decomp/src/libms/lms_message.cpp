#include "libms/libms.h"

static inline const int* Numbers(const LMS_Message* message, int block) {
  return reinterpret_cast< const int* >(message->mBlocks[block].mData);
}

LMS_Message* LMS_InitMessage(const void* data) {
  LMS_Message* message = static_cast< LMS_Message* >(LMSi_Malloc(sizeof(LMS_Message)));
  message->mData = static_cast< const uchar* >(data);
  LMSi_AnalyzeMessageBinary(message, "MsgStdBn", 3);
  message->mLabels = LMSi_SearchBlockByName(message, "LBL1");
  message->mTexts = LMSi_SearchBlockByName(message, "TXT2");
  message->mAttributes = LMSi_SearchBlockByName(message, "ATR1");
  message->mAttributeOffsets = LMSi_SearchBlockByName(message, "ATO1");
  message->mStyles = LMSi_SearchBlockByName(message, "TSY1");
  return message;
}

void LMS_CloseMessage(LMS_Message* message) {
  if (message->mBlocks != nullptr) {
    LMSi_Free(message->mBlocks);
  }
  LMSi_Free(message);
}

int LMS_SearchMessageBlockByName(const LMS_Message* message, const char* type) {
  return LMSi_SearchBlockByName(message, type);
}

LMS_BlockInfo* LMS_GetMessageBlockInfoByName(const LMS_Message* message, const char* type) {
  return LMSi_GetBlockInfoByName(message, type);
}

int LMS_GetTextNum(const LMS_Message* message) {
  if (message->mTexts == -1) {
    return -1;
  }
  return Numbers(message, message->mTexts)[0];
}

// The block starts with a hash table: how many labels have the same hash and where the first one is. Behind a label
// is the index of its text.
int LMS_GetTextIndexByLabel(const LMS_Message* message, const char* label) {
  if (message->mLabels == -1) {
    return LMS_NoLabels;
  }
  int length = 0;
  while (label[length] != '\0') {
    ++length;
  }
  const LMS_BlockInfo& block = message->mBlocks[message->mLabels];
  int slot = LMSi_GetHashTableIndexFromLabel(label, *reinterpret_cast< const uint* >(block.mData)) * 2 + 1;
  uint count = reinterpret_cast< const uint* >(block.mData)[slot];
  uint at = reinterpret_cast< const uint* >(block.mData)[slot + 1];
  for (uint i = 0; i < count; ++i) {
    int here = block.mData[at];
    ++at;
    if (here == length && LMSi_MemCmp(label, reinterpret_cast< const char* >(block.mData + at), length)) {
      return *reinterpret_cast< const int* >(block.mData + at + here);
    }
    at += here + sizeof(int);
  }
  return LMS_NotFound;
}

const void* LMS_GetText(const LMS_Message* message, int index) {
  if (message->mTexts == -1) {
    return nullptr;
  }
  const int* texts = Numbers(message, message->mTexts);
  if (index >= texts[0]) {
    return nullptr;
  }
  return reinterpret_cast< const uchar* >(texts) + uint(texts[index + 1]);
}

// In bytes, without the zero at its end.
int LMS_GetTextSize(const LMS_Message* message, int index) {
  if (message->mTexts == -1) {
    return -1;
  }
  const LMS_BlockInfo& block = message->mBlocks[message->mTexts];
  const int* texts = reinterpret_cast< const int* >(block.mData);
  if (index >= texts[0]) {
    return -1;
  }
  int end = index + 1 < texts[0] ? texts[index + 2] : block.mSize;
  int size = end - texts[index + 1];
  switch (message->mEncoding) {
  case LMS_Encoding_Utf8:
    return size - 1;
  case LMS_Encoding_Utf16:
    return size - 2;
  case LMS_Encoding_Utf32:
    return size - 4;
  }
  return -1;
}

const void* LMS_GetTextByLabel(const LMS_Message* message, const char* label) {
  int index = LMS_GetTextIndexByLabel(message, label);
  if (index < 0) {
    return nullptr;
  }
  return LMS_GetText(message, index);
}

int LMS_GetLabelByTextIndex(const LMS_Message* message, int index, char* label) {
  const LMS_BlockInfo& block = message->mBlocks[message->mLabels];
  uint at = *reinterpret_cast< const uint* >(block.mData) * 8 + 4;
  while (at < block.mSize) {
    int length = block.mData[at];
    if (*reinterpret_cast< const int* >(block.mData + at + length + 1) == index) {
      LMSi_MemCopy(label, reinterpret_cast< const char* >(block.mData + (at + 1)), length);
      label[length] = '\0';
      return 1;
    }
    at += length + 5;
  }
  return 0;
}

int LMS_GetAttributeSize(const LMS_Message* message) { return Numbers(message, message->mAttributes)[1]; }

const void* LMS_GetAttribute(const LMS_Message* message, int index) {
  const uchar* data = message->mBlocks[message->mAttributes].mData;
  return data + reinterpret_cast< const uint* >(data)[1] * index + 8;
}

const void* LMS_GetAttributeText(const LMS_Message* message, int offset) {
  return message->mBlocks[message->mAttributes].mData + offset;
}

int LMS_GetAttrFilteredOffset(const LMS_Message* message, int index) {
  if (message->mAttributeOffsets == -1) {
    return LMS_NoAttributeOffsets;
  }
  return Numbers(message, message->mAttributeOffsets)[index];
}

int LMS_GetTextStyle(const LMS_Message* message, int index) {
  if (message->mStyles == -1) {
    return LMS_NoStyles;
  }
  return Numbers(message, message->mStyles)[index];
}

int LMS_GetTextStyleByLabel(const LMS_Message* message, const char* label) {
  int index = LMS_GetTextIndexByLabel(message, label);
  if (index < 0) {
    return index;
  }
  return LMS_GetTextStyle(message, index);
}
