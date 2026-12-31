#pragma once

#include "Kyoto/CFourCC.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// A bit for each region of an area: whether there is a way there from one of them.
class CRegionConnectivityData {
public:
  explicit CRegionConnectivityData(uint numRegions);

  bool GetConnectionExistsTo(uint region) const;
  void SetConnectionExistsTo(uint region, bool exists);
  bool AllRegionsConnected() const;

  inline const rstl::vector< uint >& GetWords() const { return mWords; }

private:
  uint mNumRegions;
  rstl::vector< uint > mWords;
};
CHECK_SIZEOF(CRegionConnectivityData, 0x18);

// How the bits of all regions are kept, for several groups of connections. The class's name is a guess.
class IAreaConnectivityCompression {
public:
  virtual ~IAreaConnectivityCompression() {}
  virtual void PutTo(COutputStream& out) const = 0;
  virtual CFourCC GetFourCC() const = 0;
  virtual uint GetDataSize() const = 0;
  virtual uint GetConnectivityDataGroupSize() const = 0;
  // A group is where its data begins: its number times the size of one.
  virtual bool ConnectionExists(uint group, uint from, uint to) const = 0;
  virtual void AddRegionConnectivityData(uint group, uint region, const CRegionConnectivityData& data) = 0;
};

// Regions with the same connections share their bits.
class CDictionaryAreaConnectivityCompression : public IAreaConnectivityCompression {
public:
  static constexpr uint kFourCC = 'CCAD';

  CDictionaryAreaConnectivityCompression(uint numRegions, uint numGroups);
  explicit CDictionaryAreaConnectivityCompression(CInputStream& in);
  CDictionaryAreaConnectivityCompression(const CDictionaryAreaConnectivityCompression& other);
  ~CDictionaryAreaConnectivityCompression() override;

  void PutTo(COutputStream& out) const override;
  CFourCC GetFourCC() const override;
  uint GetDataSize() const override;
  uint GetConnectivityDataGroupSize() const override;
  bool ConnectionExists(uint group, uint from, uint to) const override;
  void AddRegionConnectivityData(uint group, uint region, const CRegionConnectivityData& data) override;

  int FindConnectivityDataIndex(const rstl::vector< uint >& words) const; // -1 when it isn't there

private:
  uint mNumRegions;
  int mNumWords; // of a region
  rstl::vector< int > mIndices;
  rstl::vector< uint > mWords;
};
CHECK_SIZEOF(CDictionaryAreaConnectivityCompression, 0x30);

// A bit for each pair of regions.
class CUpperTriangularAreaConnectivityCompression : public IAreaConnectivityCompression {
public:
  static constexpr uint kFourCC = 'CCAT';

  CUpperTriangularAreaConnectivityCompression(uint numRegions, uint numGroups);
  explicit CUpperTriangularAreaConnectivityCompression(CInputStream& in);
  CUpperTriangularAreaConnectivityCompression(const CUpperTriangularAreaConnectivityCompression& other) = default;
  ~CUpperTriangularAreaConnectivityCompression() override;

  void PutTo(COutputStream& out) const override;
  CFourCC GetFourCC() const override;
  uint GetDataSize() const override;
  uint GetConnectivityDataGroupSize() const override;
  bool ConnectionExists(uint group, uint from, uint to) const override;
  void AddRegionConnectivityData(uint group, uint region, const CRegionConnectivityData& data) override;

  uint GetTriangleIndex(uint a, uint b) const;

private:
  uint mNumRegions;
  rstl::vector< uint > mWords;
};
CHECK_SIZEOF(CUpperTriangularAreaConnectivityCompression, 0x20);

// Which regions of an area are connected, in several groups. In a group with -1 all are.
class CAreaConnectivityData {
public:
  explicit CAreaConnectivityData(uint numGroups);
  explicit CAreaConnectivityData(CInputStream& in);
  CAreaConnectivityData(const CAreaConnectivityData& other);

  void PutTo(COutputStream& out) const;
  uint GetDataSize() const;
  void CreateConnectivityCompression(uint numRegions, const rstl::vector< bool >& allConnected);
  void AddRegionConnectivityData(uint group, uint region, const CRegionConnectivityData& data);
  bool ConnectionExists(uint group, uint from, uint to) const;

private:
  rstl::vector< int > mGroups;
  rstl::single_ptr< IAreaConnectivityCompression > mCompression;
};
CHECK_SIZEOF(CAreaConnectivityData, 0x18);

class CPathConnectivityData : public CAreaConnectivityData {
public:
  // The values' names are guesses.
  enum EPathConnectivityGroup { kPCG_Ground, kPCG_Unknown1, kPCG_Unknown2, kPCG_Unknown3, kPCG_Unknown4, kPCG_Max };

  CPathConnectivityData();
  explicit CPathConnectivityData(CInputStream& in);

  void PutTo(COutputStream& out) const;
  uint GetDataSize() const;
  uint GetPathConnectivityGroupFlags(EPathConnectivityGroup group) const;
  void CreateConnectivityCompression(uint numRegions, const rstl::vector< bool >& allConnected);
  void AddRegionConnectivityData(EPathConnectivityGroup group, uint region, const CRegionConnectivityData& data);
  bool PathExists(EPathConnectivityGroup group, uint from, uint to) const;
};
CHECK_SIZEOF(CPathConnectivityData, 0x18);

class CVisibilityConnectivityData : public CAreaConnectivityData {
public:
  enum EIsEveryRegionVisible { kERV_No, kERV_Yes };

  CVisibilityConnectivityData();
  explicit CVisibilityConnectivityData(CInputStream& in);

  void PutTo(COutputStream& out) const;
  uint GetDataSize() const;
  void CreateConnectivityCompression(uint numRegions, EIsEveryRegionVisible everyRegionVisible);
  void AddRegionConnectivityData(uint region, const CRegionConnectivityData& data);
  bool LineOfSightExists(uint from, uint to) const;
};
CHECK_SIZEOF(CVisibilityConnectivityData, 0x18);
