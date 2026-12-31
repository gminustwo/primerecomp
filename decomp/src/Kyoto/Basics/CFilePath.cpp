#include "Kyoto/Basics/CFilePath.hpp"

#include "Kyoto/Basics/CCharExtras.hpp"
#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "rstl/iterator.hpp"

extern "C" {
size_t strlen(const char* text);
char* strrchr(const char* text, int c);
}

template void rstl::vector< rstl::string >::insert_into(iterator, ulong,
                                                       rstl::const_counting_iterator< rstl::string >);

const rstl::string CFilePath::skDotStr(rstl::string_l("."));
const rstl::string CFilePath::skDoubleDotStr(rstl::string_l(".."));
const rstl::string CFilePath::skDriveRootStr(rstl::string_l(":\\"));
const rstl::string CFilePath::skDriveRootForwardStr(rstl::string_l(":/"));
const rstl::string CFilePath::skNetworkStartStr(rstl::string_l("\\\\"));
const rstl::string CFilePath::skNetworkStartForwardStr(rstl::string_l("//"));
const rstl::string CFilePath::skRepositoryStartStr(rstl::string_l("$/"));

CFilePath CFilePath::GetCurrentWorkingDirectory() {
  return CFileBasics::GetCurrentWorkingDirectory();
}

CFilePath::~CFilePath() {}

CFilePath::CFilePath(EPathFlags flags)
: mNumParents(0)
, mValid(false)
, mHasDrive(false)
, mIsNetwork(false)
, mIsVariable(false)
, mRelativeRep(false)
, mForwardSlashes((flags & kPF_ForwardSlashes) != 0) {}

CFilePath::CFilePath(const char* text, EPathFlags flags)
: mNumParents(0)
, mValid(false)
, mHasDrive(false)
, mIsNetwork(false)
, mIsVariable(false)
, mRelativeRep(false)
, mForwardSlashes((flags & kPF_ForwardSlashes) != 0) {
  if (text == nullptr) {
    return;
  }
  const size_t length = strlen(text);
  if (length == 0) {
    return;
  }

  if (length > 1) {
    const char first = text[0];
    const char second = text[1];
    if ((first == '\\' && second == '\\') || (first == '/' && second == '/')) {
      text += 2;
      rstl::string name;
      if (!GetNextSegment(&name, text)) {
        return;
      }
      mIsNetwork = true;
      AddSegment(name);
    } else if (first == '$') {
      if (CCharExtras::Is(second, CCharExtras::kCF_PathSeparator)) {
        text += 2;
        rstl::string name;
        if (!GetNextSegment(&name, text)) {
          return;
        }
        mRelativeRep = true;
        AddSegment(name);
      } else if (CCharExtras::Is(second, CCharExtras::kCF_Letter)) {
        rstl::string name;
        if (!GetNextSegment(&name, text)) {
          return;
        }
        mIsVariable = true;
        AddSegment(name);
      } else {
        return;
      }
    } else if (second == ':' && CCharExtras::Is(first, CCharExtras::kCF_Letter)) {
      if (length < 3) {
        return;
      }
      text += 3;
      mHasDrive = true;
      AddSegment(rstl::string(first));
    }
  }

  rstl::string segment;
  while (GetNextSegment(&segment, text)) {
    AddSegment(segment);
  }
  FinishPath();
}

bool CFilePath::GetNextSegment(rstl::string* out, const char*& text) {
  const char* start = text;
  while (*text != '\0') {
    if (CCharExtras::Is(*text++, CCharExtras::kCF_PathSeparator)) {
      const int length = int(text - start) - 1;
      if (length > 0) {
        *out = rstl::string(start, length);
        return true;
      }
      start = text;
    }
  }

  const int length = int(text - start);
  if (length < 1) {
    return false;
  }
  *out = rstl::string(start, ulong(uint(length)));
  return true;
}

bool CFilePath::FinishPath() {
  mValid = true;
  for (int i = 0; i < mSegments.size();) {
    const rstl::string& segment = mSegments[i];
    if (segment[0] == '.' && segment.length() == 1) {
      mSegments.erase(mSegments.begin() + i);
    } else if (segment[0] == '.' && segment.length() == 2 && segment[1] == '.') {
      if (i == 0) {
        ++mNumParents;
      } else {
        --i;
        mSegments.erase(mSegments.begin() + i);
      }
      mSegments.erase(mSegments.begin() + i);
    } else {
      ++i;
    }
  }
  if (!ValidatePath()) {
    mValid = false;
  }
  return mValid;
}

rstl::string CFilePath::PathString(EPathOutputOverride override) const {
  if (!mValid) {
    return rstl::string();
  }

  const bool forward =
      override != kPOO_BackSlashes && (override == kPOO_ForwardSlashes || mForwardSlashes);
  const char separator = forward ? '/' : '\\';
  rstl::string result;
  ulong length = 12;
  for (int i = 0; i < mSegments.size(); ++i) {
    length += mSegments[i].length();
  }
  result.reserve(length);

  int first = 0;
  if (mHasDrive) {
    result += mSegments[0];
    result += forward ? skDriveRootForwardStr : skDriveRootStr;
    first = 1;
  } else if (mIsNetwork) {
    result += forward ? skNetworkStartForwardStr : skNetworkStartStr;
    result += mSegments[0];
    if (mSegments.size() > 1) {
      result += separator;
    }
    first = 1;
  }

  for (int i = 0; i < mNumParents; ++i) {
    result += '.';
    result += '.';
    if (i != mNumParents - 1) {
      result += separator;
    }
  }
  if (mNumParents > 0 && mSegments.size() > 0) {
    result += separator;
  }
  for (int i = first; i < mSegments.size(); ++i) {
    result += mSegments[i];
    if (i != mSegments.size() - 1) {
      result += separator;
    }
  }
  return result;
}

rstl::string CFilePath::PathStringRepRel() const {
  return skRepositoryStartStr + PathString(kPOO_None);
}

void CFilePath::SetFlag_RelativeRep(bool relative) { mRelativeRep = relative; }

const rstl::string& CFilePath::GetSegment(int i) const { return mSegments[i]; }

const rstl::string& CFilePath::GetLastSegment() const { return mSegments.back(); }

rstl::string CFilePath::GetFileNameWithoutExtension() const {
  if (!mValid || mSegments.size() <= 0) {
    return rstl::string();
  }
  const rstl::string& name = mSegments.back();
  const char* text = name.c_str();
  const char* dot = strrchr(text, '.');
  if (dot == nullptr) {
    return name;
  }
  return rstl::string(text, dot - text);
}

rstl::string CFilePath::GetFileExtension() const {
  if (!mValid || mSegments.size() <= 0) {
    return rstl::string();
  }
  const char* dot = strrchr(mSegments.back().c_str(), '.');
  return dot != nullptr ? rstl::string(dot) : rstl::string();
}

bool CFilePath::AddSegment(const rstl::string& segment) {
  mSegments.reserve(mSegments.size() + 1);
  mSegments.push_back(segment);
  return true;
}

bool CFilePath::InsertBaseSegment(const rstl::string& segment) {
  if (!mValid || IsAbsolute()) {
    return false;
  }
  mSegments.reserve(mSegments.size() + 1);
  mSegments.insert_into(mSegments.begin(), 1,
                        rstl::const_counting_iterator< rstl::string >(&segment, 0));
  return true;
}

bool CFilePath::ValidatePath() const {
  for (int i = 0; i < mSegments.size(); ++i) {
    if (!ValidateSegment(mSegments[i])) {
      return false;
    }
  }
  return true;
}

bool CFilePath::ValidateSegment(const rstl::string& segment) const {
  if (segment.empty()) {
    return false;
  }
  for (ulong i = 0; i < segment.length(); ++i) {
    if (!IsAllowed(segment[i])) {
      return false;
    }
  }
  return true;
}

CFilePath CFilePath::AppendPath(const CFilePath& other) const {
  if (other.IsAbsolute() || !mValid || !other.mValid) {
    return CFilePath(kPF_None);
  }
  if (other.mNumParents > 0 && mSegments.size() <= other.mNumParents) {
    return CFilePath(kPF_None);
  }

  // The path's own ".." are lost.
  CFilePath result(kPF_None);
  result.mHasDrive = mHasDrive;
  result.mIsNetwork = mIsNetwork;
  result.mIsVariable = mIsVariable;
  result.mForwardSlashes = mForwardSlashes;
  const int kept = mSegments.size() - other.mNumParents;
  result.mSegments.reserve(kept + other.mSegments.size());
  for (int i = 0; i < kept; ++i) {
    result.AddSegment(mSegments[i]);
  }
  for (int i = 0; i < other.mSegments.size(); ++i) {
    result.AddSegment(other.mSegments[i]);
  }
  result.FinishPath();
  return CFilePath(result);
}

CFilePath CFilePath::Append(const rstl::string& segment) const {
  CFilePath result(*this);
  result.AddSegment(segment);
  return result;
}

CFilePath CFilePath::ApplyRelativePath(const CFilePath& other) const {
  if (!IsAbsolute()) {
    return CFilePath(kPF_None);
  }
  return AppendPath(other);
}

CFilePath CFilePath::RelativePath(const CFilePath& other) const {
  if (!mValid || !other.mValid) {
    return CFilePath(kPF_None);
  }
  if (!(mHasDrive     ? other.mHasDrive
        : mIsNetwork  ? other.mIsNetwork
        : mIsVariable ? other.mIsVariable
                      : false)) {
    return CFilePath(kPF_None);
  }
  if (other.mSegments.size() < mSegments.size()) {
    return CFilePath(kPF_None);
  }
  for (int i = 0; i < mSegments.size(); ++i) {
    if (!CStringExtras::EquateCaseInsensitive(mSegments[i], other.mSegments[i])) {
      return CFilePath(kPF_None);
    }
  }

  CFilePath result(kPF_None);
  result.mForwardSlashes = mForwardSlashes;
  result.mNumParents = mNumParents;
  result.mSegments.reserve(other.mSegments.size() - mSegments.size());
  for (int i = mSegments.size(); i < other.mSegments.size(); ++i) {
    result.AddSegment(other.mSegments[i]);
  }
  result.FinishPath();
  return CFilePath(result);
}

CFilePath CFilePath::ParentPath(bool outside) const {
  if (!mValid) {
    return CFilePath(kPF_None);
  }
  if (IsAbsolute() && mSegments.size() < 2) {
    return CFilePath(kPF_None);
  }

  CFilePath result(kPF_None);
  result.mForwardSlashes = mForwardSlashes;
  result.mNumParents = mNumParents;
  result.mHasDrive = mHasDrive;
  result.mIsNetwork = mIsNetwork;
  result.mIsVariable = mIsVariable;
  result.mRelativeRep = mRelativeRep;
  if (mSegments.size() >= 1) {
    for (int i = 0; i < mSegments.size() - 1; ++i) {
      result.AddSegment(mSegments[i]);
    }
  } else {
    if (!outside) {
      return CFilePath(kPF_None);
    }
    ++result.mNumParents;
  }
  result.FinishPath();
  return CFilePath(result);
}

CFilePath CFilePath::FullPath() const {
  if (IsAbsolute()) {
    return *this;
  }
  return CFileBasics::GetCurrentWorkingDirectory().ApplyRelativePath(*this);
}

CFilePath CFilePath::RemoveFileExtension() const {
  if (!mValid || mSegments.size() <= 0) {
    return CFilePath(kPF_None);
  }
  const rstl::string& name = mSegments.back();
  const char* dot = strrchr(name.c_str(), '.');
  if (dot == nullptr) {
    return *this;
  }
  CFilePath result(*this);
  result.mSegments.back() = rstl::string(name.c_str(), dot - name.c_str());
  return CFilePath(result);
}

CFilePath CFilePath::AddFileExtension(const rstl::string& extension) const {
  if (!mValid || mSegments.size() <= 0) {
    return CFilePath(kPF_None);
  }
  CFilePath result(*this);
  result.mSegments.back() += extension;
  return CFilePath(result);
}

CFilePath CFilePath::ChangeFileExtension(const rstl::string& extension) const {
  return RemoveFileExtension().AddFileExtension(extension);
}

bool CFilePath::Equate(const CFilePath& other) const {
  if (mSegments.size() != other.mSegments.size() || mNumParents != other.mNumParents) {
    return false;
  }
  // The ends differ more often than the starts.
  for (int i = mSegments.size() - 1; i >= 0; --i) {
    if (!CStringExtras::EquateCaseInsensitive(mSegments[i], other.mSegments[i])) {
      return false;
    }
  }
  return true;
}

bool CFilePath::Exists() const {
  return mValid && CFileBasics::FileExists(PathString(kPOO_None));
}

CFilePath CFilePath::BuildLowerPath() const {
  CFilePath result(*this);
  for (int i = 0; i < result.mSegments.size(); ++i) {
    const rstl::string lower(CStringExtras::ConvertToLowerCase(result.mSegments[i]));
    result.mSegments[i] = lower;
  }
  return result;
}
