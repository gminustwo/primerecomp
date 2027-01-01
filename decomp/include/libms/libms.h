#pragma once

#include "types.h"

// Nintendo's message library. It reads .msbt files: texts with a label, attributes and a style each.

// One block of a file; the names are guesses. "LBL1" holds the labels, "TXT2" the texts, "ATR1" the attributes,
// "ATO1" the attributes' offsets and "TSY1" the styles.
struct LMS_BlockInfo {
  const uchar* mData; // behind the block's own 16-byte header
  char mType[4];
  uint mSize;
  ushort x10_;
};
CHECK_SIZEOF(LMS_BlockInfo, 0x18);

enum LMS_Encoding : signed char { LMS_Encoding_Utf8, LMS_Encoding_Utf16, LMS_Encoding_Utf32 };

struct LMS_Message {
  const uchar* mData;
  ulong mFileSize;
  LMS_Encoding mEncoding;
  ushort mNumBlocks;
  LMS_BlockInfo* mBlocks;
  int mLabels; // places in mBlocks, -1 for a block the file doesn't have
  int mTexts;
  int mAttributes;
  int mAttributeOffsets;
  int mStyles;
};
CHECK_SIZEOF(LMS_Message, 0x38);
CHECK_OFFSETOF(LMS_Message, mBlocks, 0x18);
CHECK_OFFSETOF(LMS_Message, mStyles, 0x30);

extern "C" {
// Instead of a text's index or a style.
enum { LMS_NotFound = -1, LMS_NoLabels = -2, LMS_NoStyles = -3, LMS_NoAttributeOffsets = -11 };

LMS_Message* LMS_InitMessage(const void* data);
void LMS_CloseMessage(LMS_Message* message);
int LMS_SearchMessageBlockByName(const LMS_Message* message, const char* type);
LMS_BlockInfo* LMS_GetMessageBlockInfoByName(const LMS_Message* message, const char* type);
int LMS_GetTextNum(const LMS_Message* message);
int LMS_GetTextIndexByLabel(const LMS_Message* message, const char* label);
const void* LMS_GetText(const LMS_Message* message, int index);
int LMS_GetTextSize(const LMS_Message* message, int index);
const void* LMS_GetTextByLabel(const LMS_Message* message, const char* label);
int LMS_GetLabelByTextIndex(const LMS_Message* message, int index, char* label);
int LMS_GetAttributeSize(const LMS_Message* message);
const void* LMS_GetAttribute(const LMS_Message* message, int index);
const void* LMS_GetAttributeText(const LMS_Message* message, int offset);
int LMS_GetAttrFilteredOffset(const LMS_Message* message, int index);
int LMS_GetTextStyle(const LMS_Message* message, int index);
int LMS_GetTextStyleByLabel(const LMS_Message* message, const char* label);

void LMSi_AnalyzeMessageHeader(LMS_Message* message);
void LMSi_AnalyzeMessageBlocks(LMS_Message* message);
void LMSi_AnalyzeMessageBinary(LMS_Message* message, const char* magic, int version);
int LMSi_SearchBlockByName(const LMS_Message* message, const char* type);
LMS_BlockInfo* LMSi_GetBlockInfoByName(const LMS_Message* message, const char* type);
uint LMSi_GetHashTableIndexFromLabel(const char* label, uint count);

typedef void* (*LMS_MallocFunc)(size_t size);
typedef void (*LMS_FreeFunc)(void* memory);
void LMS_SetMemFuncs(LMS_MallocFunc malloc, LMS_FreeFunc free);
void* LMSi_Malloc(size_t size);
void LMSi_Free(void* memory);
int LMSi_MemCmp(const char* a, const char* b, int size); // 1 for equal
void LMSi_MemCopy(char* to, const char* from, int size);
}
