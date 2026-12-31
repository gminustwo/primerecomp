#include "Kyoto/Basics/CFileBasics.hpp"

#include "Kyoto/FileSystem/CGameFile.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "rstl/new.hpp"

CFileBasics::EFileConfiguration CFileBasics::sConfig = kFC_GameFiles;

CGameFile* CFileBasics::GetOutputFile(const rstl::string& name, IAllocator::EHint hint) {
  return sConfig == kFC_GameFiles ? new ("NA", nullptr, hint) CGameFile(name) : nullptr;
}

CGameFile* CFileBasics::GetInputFile(const rstl::string& name, IAllocator::EHint hint) {
  return sConfig == kFC_GameFiles ? new ("NA", nullptr, hint) CGameFile(name) : nullptr;
}

CFilePath CFileBasics::GetCurrentWorkingDirectory() {
  if (sConfig == kFC_GameFiles) {
    return CGameFile::GetCurrentWorkingDirectory_NFS();
  }
  return CFilePath(CFilePath::kPF_None);
}

rstl::string CFileBasics::GetGameFSPath(const rstl::string& path) {
  return sConfig == kFC_GameFiles ? path : CGameFile::GetOsPath(path);
}

bool CFileBasics::FileExists(const rstl::string& path) {
  return sConfig == kFC_GameFiles ? NGameFile::file_exists(path) : false;
}

bool CFileBasics::MakeDir(const rstl::string&) { return false; }

long CFileBasics::FileModifiedTime(const rstl::string& path) {
  return sConfig == kFC_GameFiles ? NGameFile::file_modified_time(path) : 0;
}

bool CFileBasics::FileIsNewerThan(const rstl::string& path, const rstl::string& other) {
  return sConfig == kFC_GameFiles ? NGameFile::file_is_newer_than(path, other) : false;
}

bool CFileBasics::FileDelete(const rstl::string& path) {
  return sConfig == kFC_GameFiles ? NGameFile::file_delete(path) : false;
}

bool CFileBasics::FileDeleteDirectory(const rstl::string& path, ERecursive recursive) {
  if (sConfig != kFC_GameFiles) {
    return false;
  }
  return recursive == kR_Yes ? NGameFile::file_delete_directory_recursive(path)
                             : NGameFile::file_delete_directory(path);
}

bool CFileBasics::IsSafeToWrite(const rstl::string& path) {
  if (sConfig == kFC_GameFiles) {
    return NGameFile::is_safe_to_write(path);
  }
  const rstl::string file(path);
  // Without a separator the result is npos, and one more is nothing.
  return FileExists(file.substr(0ul, file.find_last_of("/:\\", rstl::string::npos, 3) + 1));
}

void CFileBasics::SetOutputConfig(EFileConfiguration config) { sConfig = config; }
