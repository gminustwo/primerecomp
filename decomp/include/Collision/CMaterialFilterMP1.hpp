#pragma once

#include "Collision/CMaterialListMP1.hpp"

class CMaterialFilterMP1 {
public:
  enum EFilterType { kFT_Always, kFT_Include, kFT_Exclude, kFT_IncludeExclude };

  inline CMaterialFilterMP1(const CMaterialListMP1& include, const CMaterialListMP1& exclude,
                            EFilterType type)
  : mInclude(include), mExclude(exclude), mType(type) {}

  static inline CMaterialFilterMP1 MakeInclude(const CMaterialListMP1& include) {
    return CMaterialFilterMP1(include, CMaterialListMP1(), kFT_Include);
  }
  static inline CMaterialFilterMP1 MakeExclude(const CMaterialListMP1& exclude) {
    return CMaterialFilterMP1(CMaterialListMP1(0xfffffffful), exclude, kFT_Exclude);
  }
  static inline CMaterialFilterMP1 MakeIncludeExclude(const CMaterialListMP1& include,
                                                      const CMaterialListMP1& exclude) {
    return CMaterialFilterMP1(include, exclude, kFT_IncludeExclude);
  }

  inline const CMaterialListMP1& GetIncludeList() const { return mInclude; }
  inline CMaterialListMP1& IncludeList() { return mInclude; }
  inline const CMaterialListMP1& GetExcludeList() const { return mExclude; }
  inline CMaterialListMP1& ExcludeList() { return mExclude; }
  inline EFilterType GetType() const { return mType; }

  bool Passes(const CMaterialListMP1& list) const;

  static const CMaterialFilterMP1 skPassEverything;

private:
  CMaterialListMP1 mInclude;
  CMaterialListMP1 mExclude;
  EFilterType mType;
};
CHECK_SIZEOF(CMaterialFilterMP1, 0x18);
