#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/iterator.hpp"
#include "rstl/pair.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "types.h"

namespace rstl {

template < typename Ch >
struct char_traits {
  static inline void copy(Ch* out, const Ch* in, ulong count) {
    for (ulong i = 0; i < count; ++i) {
      out[i] = in[i];
    }
  }
  static inline void assign(Ch* out, ulong count, Ch value) {
    for (ulong i = 0; i < count; ++i) {
      out[i] = value;
    }
  }
  static inline Ch eos() { return 0; }
  static inline bool eq(Ch a, Ch b) { return a == b; }
  static inline int compare(Ch a, Ch b) { return int(a) - int(b); }
};

template < typename Ch >
struct case_insensitive_char_traits {
  static inline void copy(Ch* out, const Ch* in, ulong count) {
    char_traits< Ch >::copy(out, in, count);
  }
  static inline void assign(Ch* out, ulong count, Ch value) {
    char_traits< Ch >::assign(out, count, value);
  }
  static inline Ch eos() { return 0; }
  static inline Ch toupper(Ch c) {
    if ((c >= 'a' && c <= 'z') || (c >= 0xe0 && c <= 0xfe)) {
      return c - 0x20;
    }
    // hiragana for katakana
    if (sizeof(Ch) > 1 && uint(c) >= 0x30a0 && uint(c) <= 0x30ff) {
      return c - 0x60;
    }
    return c;
  }
  static inline bool eq(Ch a, Ch b) { return toupper(a) == toupper(b); }
  // The other way round from char_traits, in the GameCube game too.
  static inline int compare(Ch a, Ch b) { return int(toupper(b)) - int(toupper(a)); }
};

// Text shared by its copies until one of them writes. Without a control block it belongs to someone
// else (a literal). Its lengths don't count the terminator.
template < typename Ch, typename Traits = char_traits< Ch >, typename Alloc = rmemory_allocator >
class basic_string : private Alloc {
public:
  typedef const_linear_iterator< Ch, basic_string, Alloc > const_iterator;
  typedef linear_iterator< Ch, basic_string, Alloc > iterator;
  typedef rstl::reverse_iterator< const_iterator > const_reverse_iterator;
  typedef rstl::reverse_iterator< iterator > reverse_iterator;
  typedef pair< iterator, iterator > iterator_pair;
  typedef pair< const_iterator, const_iterator > const_iterator_pair;

  static const ulong npos = ulong(-1);

  struct literal_t {};
  struct explicit_literal_t {};
  enum EStreamFormat { kSF_NullTerminated, kSF_LengthPrefixed };
  // The text follows it.
  struct control {
    ulong mCapacity; // with the terminator
    int mRefCount;
  };

  inline basic_string() : mData(null_data_ptr()), mControl(nullptr), mLength(0) {}
  basic_string(const Alloc&) : mData(null_data_ptr()), mControl(nullptr), mLength(0) {}
  basic_string(literal_t, const Ch* text, const Alloc& = Alloc())
  : mData(const_cast< Ch* >(text)), mControl(nullptr) {
    const Ch* it = text;
    while (*it != 0) {
      ++it;
    }
    mLength = uint(it - text);
  }
  basic_string(explicit_literal_t, const Ch* text, ulong length, const Alloc& = Alloc())
  : mData(const_cast< Ch* >(text)), mControl(nullptr), mLength(length) {}
  basic_string(CInputStream& in, EStreamFormat format = kSF_LengthPrefixed, const Alloc& = Alloc());
  basic_string(const Ch* text, ulong count = npos, const Alloc& = Alloc());
  // From other text: with a block of its own even when it is empty.
  template < typename Other >
  inline basic_string(const Other* first, const Other* last) {
    internal_init(first, last);
  }
  basic_string(Ch c, const Alloc& = Alloc());
  basic_string(ulong count, Ch c, const Alloc& = Alloc());
  basic_string(basic_string&& other)
  : mData(other.mData), mControl(other.mControl), mLength(other.mLength) {
    other.set_null();
  }
  basic_string(const basic_string& other)
  : mData(other.mData), mControl(other.mControl), mLength(other.mLength) {
    internal_reference();
  }
  ~basic_string() { internal_dereference(); }

  basic_string& operator=(const Ch* text) { return assign(text, npos); }
  basic_string& operator=(basic_string&& other) {
    internal_dereference();
    mData = other.mData;
    mControl = other.mControl;
    mLength = other.mLength;
    other.set_null();
    return *this;
  }
  basic_string& operator=(const basic_string& other) { return assign(other); }
  basic_string& operator=(Ch c) { return assign(c); }
  basic_string& assign(const basic_string& other);
  basic_string& assign(const Ch* text, ulong count);
  basic_string& assign(ulong count, Ch c);
  basic_string& assign(Ch c);
  basic_string& assign(const basic_string& other, ulong pos, ulong count);

  const_iterator begin() const { return const_iterator(this, 0); }
  const_iterator end() const { return const_iterator(this, mLength); }
  const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
  const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
  iterator nc_begin() {
    internal_prepare_to_write();
    return iterator(this, 0);
  }
  iterator nc_end() {
    internal_prepare_to_write();
    return iterator(this, mLength);
  }
  reverse_iterator nc_rbegin() { return reverse_iterator(nc_end()); }
  reverse_iterator nc_rend() { return reverse_iterator(nc_begin()); }
  iterator position_iterator(ulong pos) {
    return pos == npos || pos >= mLength ? nc_end() : nc_begin() + pos;
  }
  const_iterator position_iterator(ulong pos) const {
    return const_iterator(this, get_real_pos_for_begin(pos));
  }
  iterator_pair range_iterator(ulong pos, ulong count) {
    const iterator first = position_iterator(pos);
    if (count == npos || pos + count >= mLength) {
      return iterator_pair(first, nc_end());
    }
    return iterator_pair(first, first + count);
  }
  const_iterator_pair range_iterator(ulong pos, ulong count) const {
    const const_iterator first = position_iterator(pos);
    if (count == npos || pos + count >= mLength) {
      return const_iterator_pair(first, end());
    }
    return const_iterator_pair(first, first + count);
  }

  const Ch& at(ulong i) const { return mData[i]; }
  const Ch& operator[](ulong i) const { return mData[i]; }
  Ch& nc_at(ulong i) {
    internal_prepare_to_write();
    return mData[i];
  }
  const Ch* c_str() const { return mData; }
  const Ch* data() const { return mData; }
  Ch* nc_data() {
    internal_prepare_to_write();
    return mData;
  }
  ulong length() const { return mLength; }
  ulong size() const { return mLength; }
  ulong max_size() const { return 0x8000000000000000; }
  bool empty() const { return mLength == 0; }
  ulong capacity() const { return mControl != nullptr ? mControl->mCapacity : 0; }
  int refcount() const { return mControl != nullptr ? mControl->mRefCount : 0; }
  // There is no allocator to give: the game returns null.
  const Alloc& get_allocator() const;

  void reserve(ulong length) { internal_prepare_to_write(length, true); }
  void resize(ulong length, Ch fill);
  void clear() {
    internal_dereference();
    set_null();
  }
  void swap(basic_string& other);

  basic_string& append(const basic_string& other);
  basic_string& append(const Ch* text, ulong count);
  basic_string& append(ulong count, Ch c);
  basic_string& append(const basic_string& other, ulong pos, ulong count);
  basic_string& operator+=(const basic_string& other) { return append(other); }
  basic_string& operator+=(const Ch* text) { return append(text, npos); }
  basic_string& operator+=(Ch c);

  basic_string& insert(iterator at, const basic_string& other);
  basic_string& insert(iterator at, const Ch* text, ulong count);
  basic_string& insert(iterator at, ulong count, Ch c);
  basic_string& insert(iterator at, Ch c);
  template < typename It >
  basic_string& insert(iterator at, It first, It last);
  basic_string& insert(ulong pos, const basic_string& other);
  basic_string& insert(ulong pos, const basic_string& other, ulong otherPos, ulong count);
  basic_string& insert(ulong pos, const Ch* text, ulong count);
  basic_string& insert(ulong pos, ulong count, Ch c);
  basic_string& erase(iterator at);
  basic_string& erase(iterator first, iterator last);
  basic_string& erase(ulong pos = 0, ulong count = npos);
  basic_string& replace(iterator first, iterator last, const basic_string& other);
  basic_string& replace(iterator first, iterator last, const Ch* text, ulong count);
  basic_string& replace(iterator first, iterator last, ulong count, Ch c);
  basic_string& replace(ulong pos, ulong length, const basic_string& other);
  basic_string& replace(ulong pos, ulong length, const basic_string& other, ulong otherPos,
                        ulong count);
  basic_string& replace(ulong pos, ulong length, const Ch* text, ulong count);
  basic_string& replace(ulong pos, ulong length, ulong count, Ch c);

  ulong copy(Ch* out, ulong count, ulong pos) const;
  basic_string substr(ulong pos, ulong count) const;
  basic_string substr(const Ch* text, ulong count) const; // a copy of text: this isn't used
  basic_string substr_shared(ulong pos, ulong count) const;

  int compare(const basic_string& other) const;
  int compare(const Ch* text, ulong count = npos) const;
  int compare(ulong count, Ch c) const;
  int compare(ulong pos, ulong length, const basic_string& other) const;
  int compare(ulong pos, ulong length, const basic_string& other, ulong otherPos, ulong count) const;
  int compare(ulong pos, ulong length, const Ch* text, ulong count) const;

  ulong find(const basic_string& other, ulong pos = 0) const;
  ulong find(const Ch* text, ulong pos, ulong count) const;
  ulong find(Ch c, ulong pos = 0) const;
  ulong rfind(const basic_string& other, ulong pos = npos) const;
  ulong rfind(const Ch* text, ulong pos, ulong count) const;
  ulong rfind(Ch c, ulong pos = npos) const;
  ulong find_first_of(const basic_string& other, ulong pos = 0) const;
  ulong find_first_of(const Ch* text, ulong pos, ulong count) const;
  ulong find_first_of(Ch c, ulong pos = 0) const;
  ulong find_first_not_of(const basic_string& other, ulong pos = 0) const;
  ulong find_first_not_of(const Ch* text, ulong pos, ulong count) const;
  ulong find_first_not_of(Ch c, ulong pos = 0) const;
  ulong find_last_of(const basic_string& other, ulong pos = npos) const;
  ulong find_last_of(const Ch* text, ulong pos, ulong count) const;
  ulong find_last_of(Ch c, ulong pos = npos) const;
  ulong find_last_not_of(const basic_string& other, ulong pos = npos) const;
  ulong find_last_not_of(const Ch* text, ulong pos, ulong count) const;
  ulong find_last_not_of(Ch c, ulong pos = npos) const;

  void FromStream(CInputStream& in, EStreamFormat format);
  void PutTo(COutputStream& out, EStreamFormat format = kSF_LengthPrefixed) const;
  uint GetPutToSize(EStreamFormat format = kSF_LengthPrefixed) const;
  static void skip_string_in_stream(CInputStream& in, EStreamFormat format);

  ulong get_real_pos_for_begin(ulong pos) const {
    return pos == npos || pos >= mLength ? mLength : pos;
  }
  // Without text this is npos.
  ulong get_real_pos_for_end(ulong pos) const {
    return pos == npos || pos >= mLength ? mLength - 1 : pos;
  }

private:
  basic_string(Ch* data, control* ctrl, ulong length, const Alloc&)
  : mData(data), mControl(ctrl), mLength(length) {
    internal_reference();
  }

  static const Ch* null_data_ptr_const() { return &mNull; }
  static Ch* null_data_ptr() { return const_cast< Ch* >(&mNull); }
  static ulong clip(ulong value, ulong max) { return value > max ? max : value; }
  // How much of a text is meant: count npos means all of it, and it never goes past the terminator.
  static inline ulong compute_length(const Ch* text, ulong count) {
    ulong length = 0;
    while ((count == npos || length < count) && !Traits::eq(text[length], Traits::eos())) {
      ++length;
    }
    return length;
  }
  // In streams characters are bytes, or 16 bits for both wider kinds.
  static inline Ch ReadCh(CInputStream& in) {
    if constexpr (sizeof(Ch) == 1) {
      return in.ReadInt8();
    } else {
      return in.ReadUint16();
    }
  }
  static inline void WriteCh(COutputStream& out, Ch c) {
    if constexpr (sizeof(Ch) == 1) {
      out.WriteUint8(c);
    } else {
      out.WriteUint16(ushort(c));
    }
  }

  inline void set_null() {
    mData = null_data_ptr();
    mControl = nullptr;
    mLength = 0;
  }
  template < typename It >
  inline void internal_init(It first, It last);

  void internal_reference() {
    if (mControl != nullptr) {
      __atomic_fetch_add(&mControl->mRefCount, 1, __ATOMIC_ACQ_REL);
    }
  }
  void internal_dereference() {
    if (mControl != nullptr && __atomic_sub_fetch(&mControl->mRefCount, 1, __ATOMIC_ACQ_REL) == 0) {
      Alloc::deallocate(mControl);
    }
  }
  void internal_allocate(ulong capacity) {
    uchar* block;
    Alloc::allocate(block, capacity * sizeof(Ch) + sizeof(control));
    mControl = reinterpret_cast< control* >(block);
    mData = reinterpret_cast< Ch* >(mControl + 1);
    mControl->mCapacity = capacity;
    mControl->mRefCount = 1;
  }
  void internal_prepare_to_write() { internal_prepare_to_write(mLength, true); }
  void internal_prepare_to_write(ulong length, bool keep);
  void internal_make_room(ulong pos, ulong count);

  template < typename It >
  void internal_replace(iterator first, iterator last, It otherFirst, It otherLast);
  template < typename It >
  static const int internal_compare(const_iterator first, const_iterator last, It otherFirst,
                                    It otherLast);
  template < typename It, typename OtherIt >
  static const ulong internal_search(It first, It last, OtherIt otherFirst, OtherIt otherLast);
  template < typename It, typename OtherIt >
  static const ulong internal_search_of(It first, It last, OtherIt otherFirst, OtherIt otherLast);
  template < typename It, typename OtherIt >
  static const ulong internal_search_not_of(It first, It last, OtherIt otherFirst,
                                            OtherIt otherLast);
  // The searches start again from the position they began at.
  inline ulong found_after(ulong pos, ulong found) const { return found == npos ? npos : pos + found; }
  inline ulong found_before(ulong pos, ulong found, ulong length) const {
    return found == npos ? npos : pos - found - length + 1;
  }
  inline const_reverse_iterator reverse_from(ulong pos) const {
    return const_reverse_iterator(const_iterator(this, pos + 1));
  }

  static const Ch mNull;

  Ch* mData;
  control* mControl;
  ulong mLength;

  friend struct SStringLayout;
};

typedef basic_string< char > string;
typedef basic_string< char16_t > u16string; // a guess: only wstring_l names one of the wide kinds
typedef basic_string< wchar_t > wstring;
typedef basic_string< char, case_insensitive_char_traits< char > > istring;
typedef basic_string< char16_t, case_insensitive_char_traits< char16_t > > iu16string;
typedef basic_string< wchar_t, case_insensitive_char_traits< wchar_t > > wistring;

struct SStringLayout {
  CHECK_OFFSETOF(string, mData, 0x0);
  CHECK_OFFSETOF(string, mControl, 0x8);
  CHECK_OFFSETOF(string, mLength, 0x10);
  CHECK_OFFSETOF(string::control, mRefCount, 0x8);
};
CHECK_SIZEOF(string, 0x18);
CHECK_SIZEOF(string::control, 0x10);

rstl::string string_l(const char* text);
rstl::wstring wstring_l(const wchar_t* text);
rstl::u16string u16string_l(const char16_t* text);
rstl::iu16string u16istring_l(const char16_t* text);
rstl::istring istring_l(const char* text);
rstl::wistring wistring_l(const wchar_t* text);

rstl::string operator+(const string& a, const string& b);
rstl::string operator+(const char* a, const string& b);
rstl::u16string operator+(const char16_t* a, const u16string& b);
inline rstl::string operator+(const string& a, const char* b) {
  rstl::string result(a);
  result += b;
  return result;
}

// Text in quotes becomes a string first: str == rstl::string_l("text").
template < typename Ch, typename Traits, typename Alloc >
inline bool operator==(const basic_string< Ch, Traits, Alloc >& a,
                       const basic_string< Ch, Traits, Alloc >& b) {
  return a.length() == b.length() && a.compare(b) == 0;
}
template < typename Ch, typename Traits, typename Alloc >
inline bool operator!=(const basic_string< Ch, Traits, Alloc >& a,
                       const basic_string< Ch, Traits, Alloc >& b) {
  return !(a == b);
}
template < typename Ch, typename Traits, typename Alloc >
inline bool operator<(const basic_string< Ch, Traits, Alloc >& a,
                      const basic_string< Ch, Traits, Alloc >& b) {
  return a.compare(b) < 0;
}

} // namespace rstl

#include "rstl/string.inl"
