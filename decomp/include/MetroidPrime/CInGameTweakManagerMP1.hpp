#pragma once

#include "Kyoto/CObjectId.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CTextInStream;
class CTextOutStream;

// A named value that could be changed while the game ran.
class CTweakValueMP1 {
public:
  struct Audio {
    inline Audio(float fadeIn, float fadeOut, float volume, const rstl::string& fileName,
                 const CObjectId& resId)
    : mFadeIn(fadeIn), mFadeOut(fadeOut), mVolume(volume), mFileName(fileName), mResId(resId) {}

    static inline Audio None() {
      return Audio(0.0f, 0.0f, 0.0f, rstl::string_l(""), gkInvalidAssetId);
    }

    inline float GetFadeIn() const { return mFadeIn; }
    inline float GetFadeOut() const { return mFadeOut; }
    inline float GetVolume() const { return mVolume; }
    inline const rstl::string& GetFileName() const { return mFileName; }
    inline const CObjectId& GetResId() const { return mResId; }

    float mFadeIn;
    float mFadeOut;
    float mVolume;
    rstl::string mFileName;
    CObjectId mResId;
  };
  enum EType {
    kT_Invalid = -1,
    kT_String,
    kT_Int,
    kT_Real,
    kT_Bool,
    kT_Audio,
  };

  CTweakValueMP1();
  CTweakValueMP1(CTextInStream& in);

  static CTweakValueMP1 CreateString(const rstl::string& name, const rstl::string& value);
  static CTweakValueMP1 CreateInt(const rstl::string& name, int value);
  static CTweakValueMP1 CreateReal(const rstl::string& name, float value);
  static CTweakValueMP1 CreateBool(const rstl::string& name, bool value);
  static CTweakValueMP1 CreateAudio(const rstl::string& name, const Audio& value);

  void PutTo(CTextOutStream& out) const;
  void SetValueFromString(const rstl::string& str);
  rstl::string GetValueAsString() const;

  inline const rstl::string& GetName() const { return mName; }
  inline EType GetType() const { return mType; }
  inline const Audio& GetAudio() const { return mAudio; }

private:
  inline CTweakValueMP1(const rstl::string& name, EType type, const Audio& audio,
                        const rstl::string& str)
  : mName(name), mType(type), mAudio(audio), mString(str) {}

  rstl::string mName;
  EType mType;
  Audio mAudio;
  rstl::string mString;
  union {
    int mInt;
    float mReal;
    bool mBool;
  };

  friend struct STweakValueLayoutMP1;
};

struct STweakValueLayoutMP1 {
  CHECK_OFFSETOF(CTweakValueMP1::Audio, mFileName, 0x10);
  CHECK_OFFSETOF(CTweakValueMP1::Audio, mResId, 0x28);
  CHECK_OFFSETOF(CTweakValueMP1, mType, 0x18);
  CHECK_OFFSETOF(CTweakValueMP1, mAudio, 0x20);
  CHECK_OFFSETOF(CTweakValueMP1, mString, 0x58);
  CHECK_OFFSETOF(CTweakValueMP1, mInt, 0x70);
};
CHECK_SIZEOF(CTweakValueMP1::Audio, 0x38);
CHECK_SIZEOF(CTweakValueMP1, 0x78);

// Text files of tweak values, and the music they set for worlds and areas.
class CInGameTweakManagerMP1 {
public:
  CInGameTweakManagerMP1();

  void AddTweakValue(const CTweakValueMP1& value);
  bool HasTweakValue(const rstl::string& name) const;
  // An invalid value if there is none of that name.
  const CTweakValueMP1& GetTweakValue(const rstl::string& name) const;

  void Read(CTextInStream& in);
  void ReadTweakValue(CTextInStream& in);
  void PutTo(CTextOutStream& out) const;
  // These no longer do anything.
  bool ReadFromPCHost(const rstl::string& fileName);
  bool WriteToPCHost(const rstl::string& fileName) const;

  static rstl::string GetIdentifierForWorldDefaultMusic(CObjectId world);
  static rstl::string GetIdentifierForMidiEvent(CObjectId world, CObjectId area,
                                                const rstl::string& name);
  static rstl::string GetIdentifierForMusicEvent(CObjectId area, const rstl::string& name);
  rstl::vector< CTweakValueMP1 > GetTweaksInWorld(CObjectId world) const;
  rstl::vector< CObjectId > GetSongAssetsInWorld(CObjectId world) const;

private:
  rstl::vector< CTweakValueMP1 > mValues;
};
CHECK_SIZEOF(CInGameTweakManagerMP1, 0x10);

extern CInGameTweakManagerMP1* gpTweakManager;
