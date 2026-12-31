#pragma once

#include "Kyoto/FileSystem/CFSId.hpp"

class CFSCommand;
class CFSList;
class CFSRequest;
class IFSDevice;

// Passes on to the device that is given, or to all of them.
class CFSManager {
public:
  CFSManager();

  void RunCommand(CFSCommand& command, IFSDevice& device);
  CFSId IssueRequest(CFSRequest& request, IFSDevice& device);
  bool Cancel(const CFSId& id);
  bool Wait(const CFSId& id);
  void Update();
  void Flush();
  void Print() const;
  bool IsComplete(const CFSId& id);
  void Clean(CFSList& completed);
  void Suspend();
  void Resume();
};
