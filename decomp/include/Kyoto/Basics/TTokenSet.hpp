#pragma once

#include "types.h"

// The names of an enum's values. A list ends with an entry without a name, whose value is given for
// names that aren't in it. Member names are guesses.
template < typename E >
class TTokenSet {
public:
  struct SToken {
    const char* mName;
    E mToken;
  };

  explicit constexpr TTokenSet(const SToken* tokens) : mTokens(tokens) {}

  inline const char* GetNameByToken(E token) const {
    static const char* skBadString = "__BAD_TOKEN__";
    for (const SToken* at = mTokens; at->mName != nullptr; ++at) {
      if (at->mToken == token) {
        return at->mName;
      }
    }
    return skBadString;
  }
  // Upper and lower case are the same.
  inline E GetTokenByName(const char* name) const {
    const SToken* at = mTokens;
    while (at->mName != nullptr && !EquateCaseInsensitive(name, at->mName)) {
      ++at;
    }
    return at->mToken;
  }

private:
  static inline char ToLowerCase(char c) { return c >= 'A' && c <= 'Z' ? char(c + ' ') : c; }
  static inline bool EquateCaseInsensitive(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) {
      return false;
    }
    while (*a != '\0') {
      if (*b == '\0' || ToLowerCase(*a) != ToLowerCase(*b)) {
        return false;
      }
      ++a;
      ++b;
    }
    return *b == '\0';
  }

  const SToken* mTokens;
};
