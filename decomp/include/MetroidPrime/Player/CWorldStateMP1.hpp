#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CMapWorldInfoMP1.hpp"
#include "MetroidPrime/CScriptMailboxMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

class CWorldStateMP1 {
public:
  CWorldStateMP1(CObjectId world);
  CWorldStateMP1(CInputStream& in, uint version);
  void PutTo(COutputStream& out) const;

  CObjectId GetWorldAssetId() const;
  rstl::ncrc_ptr< CScriptMailboxMP1 >& Mailbox();
  rstl::ncrc_ptr< CMapWorldInfoMP1 >& MapWorldInfo();
  rstl::rc_ptr< CScriptMailboxMP1 > GetMailbox() const;
  rstl::rc_ptr< CMapWorldInfoMP1 > GetMapWorldInfo() const;
  CObjectId GetCurrentArea() const;
  void SetCurrentArea(CObjectId area);
  CObjectId GetDesiredAreaAssetId() const;
  void SetDesiredAreaAssetId(CObjectId area);

private:
  CObjectId mWorldAssetId;
  CObjectId mCurrentArea;
  rstl::ncrc_ptr< CScriptMailboxMP1 > mMailbox;
  rstl::ncrc_ptr< CMapWorldInfoMP1 > mMapWorldInfo;
  CObjectId mDesiredAreaAssetId;
};
CHECK_SIZEOF(CWorldStateMP1, 0x50);
