#pragma once

#include "Kyoto/DataBag/CGroupDataBag.hpp"
#include "Kyoto/Streams/CDataStream.hpp"

// The data that was read so far, for what inherits from it.
class CDataBagLoadContext {
public:
  CDataBagLoadContext();
  ~CDataBagLoadContext();

  void AddData(const rstl::ncrc_ptr< CGroupDataBag >& data);
  void AddFix(const CGuid& data, const CGuid& parent); // its parent isn't there yet
  void ReserveBack(int count);
  bool PatchInheritance();

  // null: none
  const rstl::ncrc_ptr< CGroupDataBag >* GetDataById(const CGuid& id) const;
  rstl::ncrc_ptr< CGroupDataBag >* DataById(const CGuid& id);

private:
  rstl::vector< rstl::ncrc_ptr< CGroupDataBag > > mData;
  rstl::vector< CGuid > mFixes; // in pairs
};
CHECK_SIZEOF(CDataBagLoadContext, 0x20);

class CDataStreamDataBagContext : public CDataStreamContext {
public:
  CDataStreamDataBagContext(CDataBagLoadContext& context, CDataStream& stream);
  ~CDataStreamDataBagContext() override;

  inline CDataBagLoadContext& GetContext() const { return mContext; }

  static const CGuid skDataContextId;

private:
  CDataBagLoadContext& mContext;
};
CHECK_SIZEOF(CDataStreamDataBagContext, 0x30);
