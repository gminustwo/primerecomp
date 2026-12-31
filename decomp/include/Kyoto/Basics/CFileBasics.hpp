#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Basics/CFilePath.hpp"
#include "rstl/string.hpp"

class CGameFile;

// Files by name, for code that doesn't care where they are.
class CFileBasics {
public:
  enum EFileConfiguration {
    kFC_GameFiles,
    kFC_NoFiles, // a guess: with anything but the first one there are none
  };
  enum ERecursive { kR_No, kR_Yes };

  static inline EFileConfiguration GetFileConfiguration() { return sConfig; } // the name is a guess

  // Null when there are no files.
  static CGameFile* GetInputFile(const rstl::string& name, IAllocator::EHint hint);
  static CGameFile* GetOutputFile(const rstl::string& name, IAllocator::EHint hint);
  static CFilePath GetCurrentWorkingDirectory();
  static rstl::string GetGameFSPath(const rstl::string& path);
  static bool FileExists(const rstl::string& path);
  static bool MakeDir(const rstl::string& path);
  static long FileModifiedTime(const rstl::string& path);
  static bool FileIsNewerThan(const rstl::string& path, const rstl::string& other);
  static bool FileDelete(const rstl::string& path);
  static bool FileDeleteDirectory(const rstl::string& path, ERecursive recursive);
  static bool IsSafeToWrite(const rstl::string& path);
  static void SetOutputConfig(EFileConfiguration config);

private:
  static EFileConfiguration sConfig;
};
