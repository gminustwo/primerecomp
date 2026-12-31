#pragma once

#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A path in its parts. Where it starts can be a drive ("c:\\"), a computer in the network ("\\\\"), a
// variable ("$name") or the repository ("$/"); without any of them it is relative.
class CFilePath {
public:
  enum EPathFlags {
    kPF_None = 0,
    kPF_ForwardSlashes = 1 << 0,
  };
  enum EPathOutputOverride {
    kPOO_None,
    kPOO_BackSlashes,
    kPOO_ForwardSlashes,
  };

  explicit CFilePath(EPathFlags flags);
  CFilePath(const char* text, EPathFlags flags);
  ~CFilePath();

  static CFilePath GetCurrentWorkingDirectory();

  // Empty when the path isn't valid.
  rstl::string PathString(EPathOutputOverride override) const;
  rstl::string PathStringRepRel() const;
  void SetFlag_RelativeRep(bool relative);

  inline const rstl::vector< rstl::string >& GetSegments() const { return mSegments; } // the name is a guess
  const rstl::string& GetSegment(int i) const;
  const rstl::string& GetLastSegment() const;
  rstl::string GetFileNameWithoutExtension() const;
  rstl::string GetFileExtension() const; // with its dot

  bool AddSegment(const rstl::string& segment);
  bool InsertBaseSegment(const rstl::string& segment);

  bool ValidatePath() const;
  bool ValidateSegment(const rstl::string& segment) const;

  // What can't be done gives an empty path that isn't valid.
  CFilePath AppendPath(const CFilePath& other) const;
  CFilePath Append(const rstl::string& segment) const;
  CFilePath ApplyRelativePath(const CFilePath& other) const;
  CFilePath RelativePath(const CFilePath& other) const; // from here to there, when it is below
  CFilePath ParentPath(bool outside) const;
  CFilePath FullPath() const;
  CFilePath RemoveFileExtension() const;
  CFilePath AddFileExtension(const rstl::string& extension) const;
  CFilePath ChangeFileExtension(const rstl::string& extension) const;
  CFilePath BuildLowerPath() const;

  bool Equate(const CFilePath& other) const;
  bool Exists() const;

private:
  static const rstl::string skDotStr;
  static const rstl::string skDoubleDotStr;
  static const rstl::string skDriveRootStr;
  static const rstl::string skDriveRootForwardStr;
  static const rstl::string skNetworkStartStr;
  static const rstl::string skNetworkStartForwardStr;
  static const rstl::string skRepositoryStartStr;

  bool GetNextSegment(rstl::string* out, const char*& text);
  // Takes "." and ".." out.
  bool FinishPath();

  inline bool IsAbsolute() const { return mHasDrive || mIsNetwork || mIsVariable; }
  static inline bool IsAllowed(char c) {
    switch (c) {
    case '"':
    case '*':
    case '/':
    case ':':
    case '<':
    case '>':
    case '?':
    case '\\':
    case '|':
      return false;
    default:
      return true;
    }
  }

  rstl::vector< rstl::string > mSegments;
  int mNumParents; // how many ".." at the start
  bool mValid;
  bool mHasDrive;
  bool mIsNetwork;
  bool mIsVariable;
  bool mRelativeRep;
  bool mForwardSlashes;
};
CHECK_SIZEOF(CFilePath, 0x20);
