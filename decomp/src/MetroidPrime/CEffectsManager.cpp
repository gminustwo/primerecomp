#include "MetroidPrime/CEffectsManager.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/NEffectUtils.hpp"

CEffectsManager::CEffectsManager() { mEffects.reserve(64); }

CEffectsManager::~CEffectsManager() {}

bool CEffectsManager::InternalAddCharacter(const rstl::ncrc_ptr< CChar >& character) {
  for (int i = 0; i < mCharacters.size(); ++i) {
    if (mCharacters[i].get() == character.get()) {
      return false;
    }
  }
  if (ulong(long(mCharacters.capacity())) < ulong(long(mCharacters.size() + 1))) {
    mCharacters.reserve(ulong(long(mCharacters.capacity())) + 8);
  }
  mCharacters.push_back(character);
  return true;
}

bool CEffectsManager::AddCharacter(const rstl::ncrc_ptr< CChar >& character) {
  if (!character->KeepOnlyDeathEffects()) {
    return false;
  }
  return InternalAddCharacter(character);
}

void CEffectsManager::RemoveCharacter(const rstl::ncrc_ptr< CChar >& character) {
  for (rstl::ncrc_ptr< CChar >& mine : mCharacters) {
    if (mine.get() == character.get()) {
      mCharacters.erase(&mine);
      return;
    }
  }
}

void CEffectsManager::Update(double dt, CStateManager& mgr) {
  const NParticle::TUpdateFlags flags = NEffectUtils::get_update_flags(mgr);
  for (rstl::vector< rstl::single_ptr< CParticleGen > >::iterator it = mEffects.begin(); it != mEffects.end();) {
    if ((*it)->IsSystemDeletable()) {
      if (it != mEffects.end()) {
        *it = rstl::move(mEffects.back());
        mEffects.pop_back();
      }
    } else {
      (*it)->Update(float(dt), flags);
      ++it;
    }
  }

  for (int i = 0; i < mCharacters.size(); ++i) {
    CChar* const character = mCharacters[i].get();
    if (character == nullptr) {
      continue;
    }
    character->AdvanceEffects(dt, flags);
    if (character->AreEffectsDeletable()) {
      mCharacters.erase(mCharacters.begin() + i);
      --i;
    }
  }
}

void CEffectsManager::Clear() {
  mCharacters.clear();
  mEffects.clear();
}
