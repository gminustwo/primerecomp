#pragma once

// The larger members of basic_string; included by string.hpp.

namespace rstl {

template < typename Ch, typename Traits, typename Alloc >
void basic_string< Ch, Traits, Alloc >::internal_prepare_to_write(ulong length, bool keep) {
  const ulong needed = length + 1;
  ulong capacity = needed;
  if (mControl != nullptr) {
    if (mControl->mRefCount == 1 && mControl->mCapacity >= needed) {
      return;
    }
    if (mControl->mCapacity < needed) {
      capacity = mControl->mCapacity > 8 ? mControl->mCapacity : 8;
      while (capacity < needed) {
        capacity *= 2;
      }
    }
  }

  uchar* block;
  Alloc::allocate(block, capacity * sizeof(Ch) + sizeof(control));
  control* ctrl = reinterpret_cast< control* >(block);
  Ch* data = reinterpret_cast< Ch* >(ctrl + 1);
  ctrl->mCapacity = capacity;
  ctrl->mRefCount = 1;
  if (keep) {
    Traits::copy(data, mData, mLength);
    data[mLength] = Traits::eos();
  }
  internal_dereference();
  mData = data;
  mControl = ctrl;
}

// Moves what is at pos and after it, the terminator too, to make room for count characters.
template < typename Ch, typename Traits, typename Alloc >
void basic_string< Ch, Traits, Alloc >::internal_make_room(ulong pos, ulong count) {
  if (count == 0) {
    return;
  }
  internal_prepare_to_write(mLength + count, true);
  Ch* data = mData;
  for (ulong left = mLength - pos + 1; left != 0; --left) {
    data[pos + left - 1 + count] = data[pos + left - 1];
  }
  mLength += count;
}

template < typename Ch, typename Traits, typename Alloc >
template < typename It >
inline void basic_string< Ch, Traits, Alloc >::internal_init(It first, It last) {
  const ulong length = last - first;
  internal_allocate(length + 1);
  Ch* out = mData;
  ulong i = 0;
  for (It it = first; it != last; ++it, ++i) {
    out[i] = *it;
  }
  out[i] = Traits::eos();
  mLength = length;
}

template < typename Ch, typename Traits, typename Alloc >
inline basic_string< Ch, Traits, Alloc >::basic_string(CInputStream& in, EStreamFormat format,
                                                       const Alloc&)
: mData(null_data_ptr()), mControl(nullptr), mLength(0) {
  if (format == kSF_LengthPrefixed) {
    const int length = in.ReadInt32();
    if (length <= 0) {
      return;
    }
    internal_allocate(ulong(length) + 1);
    mLength = uint(length);
    in.Get(mData, mLength * sizeof(Ch), CInputStream::kRA_Advance);
    mData[mLength] = Traits::eos();
    // Put turns 16 bits around, however wide a character is.
    if (sizeof(Ch) > 1 && in.GetEndian() == CInputStream::kFEM_Big) {
      for (ulong i = 0; i < ulong(uint(length)); ++i) {
        if constexpr (sizeof(Ch) == 2) {
          mData[i] = __builtin_bswap16(mData[i]);
        } else {
          mData[i] = __builtin_bswap32(mData[i]);
        }
      }
    }
  } else if (format == kSF_NullTerminated) {
    Ch buffer[0x401];
    int count = 0;
    for (Ch c = ReadCh(in); c != 0; c = ReadCh(in)) {
      buffer[count++] = c;
      if (count == 0x400) {
        buffer[0x400] = 0;
        append(buffer, npos);
        count = 0;
      }
    }
    if (count != 0) {
      buffer[count] = 0;
      append(buffer, npos);
    }
  }
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >::basic_string(const Ch* text, ulong count, const Alloc&) {
  if (count == 0 && Traits::eq(*text, Traits::eos())) {
    set_null();
    return;
  }
  const ulong length = compute_length(text, count);
  internal_allocate(length + 1);
  mLength = length;
  Traits::copy(mData, text, length);
  mData[length] = Traits::eos();
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >::basic_string(Ch c, const Alloc&) {
  internal_allocate(2);
  mData[0] = c;
  mData[1] = Traits::eos();
  mLength = 1;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >::basic_string(ulong count, Ch c, const Alloc&) {
  internal_allocate(count + 1);
  Traits::assign(mData, count, c);
  mData[count] = Traits::eos();
  mLength = count;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::assign(const basic_string& other) {
  if (mControl != nullptr && mControl == other.mControl) {
    return *this; // even when they are different parts of the text (substr_shared)
  }
  internal_dereference();
  mControl = other.mControl;
  mData = other.mData;
  mLength = other.mLength;
  internal_reference();
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >& basic_string< Ch, Traits, Alloc >::assign(const Ch* text,
                                                                             ulong count) {
  const ulong length = compute_length(text, count);
  internal_prepare_to_write(length, false);
  Traits::copy(mData, text, length);
  mLength = length;
  mData[length] = Traits::eos();
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >& basic_string< Ch, Traits, Alloc >::assign(ulong count, Ch c) {
  internal_prepare_to_write(count, false);
  Traits::assign(mData, count, c);
  mLength = count;
  mData[count] = Traits::eos();
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >& basic_string< Ch, Traits, Alloc >::assign(Ch c) {
  internal_prepare_to_write(1, false);
  mData[0] = c;
  mData[1] = Traits::eos();
  mLength = 1;
  return *this;
}

// The game holds pos against this string's length, not the other's.
template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::assign(const basic_string& other, ulong pos, ulong count) {
  pos = clip(pos, mLength);
  count = clip(count == npos ? other.mLength : count, other.mLength - pos);
  internal_prepare_to_write(mLength + count, true);
  Traits::copy(mData, other.mData + pos, count);
  mLength = count;
  mData[count] = Traits::eos();
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
const Alloc& basic_string< Ch, Traits, Alloc >::get_allocator() const {
  return *reinterpret_cast< const Alloc* >(0ul);
}

template < typename Ch, typename Traits, typename Alloc >
void basic_string< Ch, Traits, Alloc >::resize(ulong length, Ch fill) {
  if (mLength == length) {
    return;
  }
  internal_prepare_to_write(length, true);
  if (mLength < length) {
    Traits::assign(mData + mLength, length - mLength, fill);
  }
  mLength = length;
  mData[length] = Traits::eos();
}

template < typename Ch, typename Traits, typename Alloc >
void basic_string< Ch, Traits, Alloc >::swap(basic_string& other) {
  Ch* data = mData;
  mData = other.mData;
  other.mData = data;
  control* ctrl = mControl;
  mControl = other.mControl;
  other.mControl = ctrl;
  const ulong length = mLength;
  mLength = other.mLength;
  other.mLength = length;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::append(const basic_string& other) {
  internal_prepare_to_write(mLength + other.mLength, true);
  Traits::copy(mData + mLength, other.mData, other.mLength);
  mLength += other.mLength;
  mData[mLength] = Traits::eos();
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >& basic_string< Ch, Traits, Alloc >::append(const Ch* text,
                                                                             ulong count) {
  const ulong length = compute_length(text, count);
  internal_prepare_to_write(mLength + length, true);
  Traits::copy(mData + mLength, text, length);
  mLength += length;
  mData[mLength] = Traits::eos();
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >& basic_string< Ch, Traits, Alloc >::append(ulong count, Ch c) {
  internal_prepare_to_write(mLength + count, true);
  Traits::assign(mData + mLength, count, c);
  mLength += count;
  mData[mLength] = Traits::eos();
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::append(const basic_string& other, ulong pos, ulong count) {
  pos = clip(pos, other.mLength);
  count = clip(count == npos ? other.mLength : count, other.mLength - pos);
  internal_prepare_to_write(mLength + count, true);
  Traits::copy(mData + mLength, other.mData + pos, count);
  mLength += count;
  mData[mLength] = Traits::eos();
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >& basic_string< Ch, Traits, Alloc >::operator+=(Ch c) {
  internal_prepare_to_write(mLength + 1, true);
  mData[mLength] = c;
  ++mLength;
  mData[mLength] = Traits::eos();
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::insert(iterator at, const basic_string& other) {
  internal_make_room(at.get_position(), other.mLength);
  Traits::copy(mData + at.get_position(), other.mData, other.mLength);
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::insert(iterator at, const Ch* text, ulong count) {
  const ulong length = compute_length(text, count);
  internal_make_room(at.get_position(), length);
  Traits::copy(mData + at.get_position(), text, length);
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::insert(iterator at, ulong count, Ch c) {
  internal_make_room(at.get_position(), count);
  Traits::assign(mData + at.get_position(), count, c);
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >& basic_string< Ch, Traits, Alloc >::insert(iterator at, Ch c) {
  internal_make_room(at.get_position(), 1);
  mData[at.get_position()] = c;
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
template < typename It >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::insert(iterator at, It first, It last) {
  internal_make_room(at.get_position(), last - first);
  Ch* out = mData + at.get_position();
  for (; first != last; ++first, ++out) {
    *out = *first;
  }
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::insert(ulong pos, const basic_string& other) {
  return insert(iterator(this, clip(pos, mLength)), other);
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::insert(ulong pos, const basic_string& other, ulong otherPos,
                                          ulong count) {
  pos = clip(pos, mLength);
  otherPos = clip(otherPos, other.mLength);
  count = clip(count == npos ? other.mLength : count, other.mLength - otherPos);
  internal_make_room(pos, count);
  Traits::copy(mData + pos, other.mData + otherPos, count);
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::insert(ulong pos, const Ch* text, ulong count) {
  return insert(iterator(this, clip(pos, mLength)), text, count);
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::insert(ulong pos, ulong count, Ch c) {
  return insert(iterator(this, clip(pos, mLength)), count, c);
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >& basic_string< Ch, Traits, Alloc >::erase(iterator at) {
  internal_prepare_to_write();
  const ulong pos = at.get_position();
  Traits::copy(mData + pos, mData + pos + 1, mLength - pos);
  --mLength;
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::erase(iterator first, iterator last) {
  const ulong count = last - first;
  internal_prepare_to_write();
  Traits::copy(mData + first.get_position(), mData + last.get_position(),
               mLength - last.get_position() + 1);
  mLength -= count;
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >& basic_string< Ch, Traits, Alloc >::erase(ulong pos,
                                                                            ulong count) {
  pos = clip(pos, mLength);
  count = clip(count == npos ? mLength : count, mLength - pos);
  internal_prepare_to_write();
  Traits::copy(mData + pos, mData + pos + count, mLength - pos - count + 1);
  mLength -= count;
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
template < typename It >
void basic_string< Ch, Traits, Alloc >::internal_replace(iterator first, iterator last,
                                                         It otherFirst, It otherLast) {
  while (first != last || otherFirst != otherLast) {
    if (first == last) {
      ulong pos = last.get_position();
      internal_make_room(pos, otherLast - otherFirst);
      for (; otherFirst != otherLast; ++otherFirst, ++pos) {
        mData[pos] = *otherFirst;
      }
      return;
    }
    if (otherFirst == otherLast) {
      erase(first, last);
      return;
    }
    const Ch c = *otherFirst;
    ++otherFirst;
    *first = c;
    ++first;
  }
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::replace(iterator first, iterator last,
                                           const basic_string& other) {
  internal_replace(first, last, other.begin(), other.end());
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::replace(iterator first, iterator last, const Ch* text,
                                           ulong count) {
  internal_replace(first, last, text, text + compute_length(text, count));
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::replace(iterator first, iterator last, ulong count, Ch c) {
  internal_replace(first, last, const_counting_iterator< Ch >(&c, 0),
                   const_counting_iterator< Ch >(&c, count));
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::replace(ulong pos, ulong length, const basic_string& other) {
  const iterator_pair range = range_iterator(pos, length);
  return replace(range.first, range.second, other);
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::replace(ulong pos, ulong length, const basic_string& other,
                                           ulong otherPos, ulong count) {
  const iterator_pair range = range_iterator(pos, length);
  const const_iterator_pair from = other.range_iterator(otherPos, count);
  internal_replace(range.first, range.second, from.first, from.second);
  return *this;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::replace(ulong pos, ulong length, const Ch* text, ulong count) {
  const iterator_pair range = range_iterator(pos, length);
  return replace(range.first, range.second, text, count);
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >&
basic_string< Ch, Traits, Alloc >::replace(ulong pos, ulong length, ulong count, Ch c) {
  const iterator_pair range = range_iterator(pos, length);
  return replace(range.first, range.second, count, c);
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::copy(Ch* out, ulong count, ulong pos) const {
  if (count == 0) {
    return 0;
  }
  count = clip(count, mLength - pos);
  Traits::copy(out, mData + pos, count);
  return count;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc > basic_string< Ch, Traits, Alloc >::substr(ulong pos,
                                                                            ulong count) const {
  const const_iterator_pair range = range_iterator(pos, count);
  basic_string result;
  result.internal_init(range.first, range.second);
  return result;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc > basic_string< Ch, Traits, Alloc >::substr(const Ch* text,
                                                                            ulong count) const {
  basic_string result;
  result.internal_init(text, text + compute_length(text, count));
  return result;
}

template < typename Ch, typename Traits, typename Alloc >
basic_string< Ch, Traits, Alloc >
basic_string< Ch, Traits, Alloc >::substr_shared(ulong pos, ulong count) const {
  const const_iterator_pair range = range_iterator(pos, count);
  return basic_string(mData + pos, mControl, range.second - range.first, Alloc());
}

template < typename Ch, typename Traits, typename Alloc >
template < typename It >
const int basic_string< Ch, Traits, Alloc >::internal_compare(const_iterator first,
                                                              const_iterator last, It otherFirst,
                                                              It otherLast) {
  for (; first != last && otherFirst != otherLast; ++first, ++otherFirst) {
    const int difference = Traits::compare(*first, *otherFirst);
    if (difference != 0) {
      return difference;
    }
  }
  if (first == last && otherFirst != otherLast) {
    return -1;
  }
  return first != last;
}

template < typename Ch, typename Traits, typename Alloc >
template < typename It, typename OtherIt >
const ulong basic_string< Ch, Traits, Alloc >::internal_search(It first, It last,
                                                               OtherIt otherFirst,
                                                               OtherIt otherLast) {
  if (otherFirst == otherLast) {
    return 0;
  }
  ulong index = 0;
  for (; first != last; ++first, ++index) {
    It it = first;
    OtherIt other = otherFirst;
    while (it != last && Traits::eq(*it, *other)) {
      ++it;
      ++other;
      if (other == otherLast) {
        return index;
      }
    }
  }
  return npos;
}

template < typename Ch, typename Traits, typename Alloc >
template < typename It, typename OtherIt >
const ulong basic_string< Ch, Traits, Alloc >::internal_search_of(It first, It last,
                                                                  OtherIt otherFirst,
                                                                  OtherIt otherLast) {
  ulong index = 0;
  for (; first != last; ++first, ++index) {
    for (OtherIt other = otherFirst; other != otherLast; ++other) {
      if (Traits::eq(*first, *other)) {
        return index;
      }
    }
  }
  return npos;
}

template < typename Ch, typename Traits, typename Alloc >
template < typename It, typename OtherIt >
const ulong basic_string< Ch, Traits, Alloc >::internal_search_not_of(It first, It last,
                                                                      OtherIt otherFirst,
                                                                      OtherIt otherLast) {
  ulong index = 0;
  for (; first != last; ++first, ++index) {
    OtherIt other = otherFirst;
    while (other != otherLast && !Traits::eq(*first, *other)) {
      ++other;
    }
    if (other == otherLast) {
      return index;
    }
  }
  return npos;
}

template < typename Ch, typename Traits, typename Alloc >
int basic_string< Ch, Traits, Alloc >::compare(const basic_string& other) const {
  return internal_compare(begin(), end(), other.begin(), other.end());
}

template < typename Ch, typename Traits, typename Alloc >
int basic_string< Ch, Traits, Alloc >::compare(const Ch* text, ulong count) const {
  return internal_compare(begin(), end(), text, text + compute_length(text, count));
}

template < typename Ch, typename Traits, typename Alloc >
int basic_string< Ch, Traits, Alloc >::compare(ulong count, Ch c) const {
  return internal_compare(begin(), end(), const_counting_iterator< Ch >(&c, 0),
                          const_counting_iterator< Ch >(&c, count));
}

template < typename Ch, typename Traits, typename Alloc >
int basic_string< Ch, Traits, Alloc >::compare(ulong pos, ulong length,
                                               const basic_string& other) const {
  const const_iterator_pair range = range_iterator(pos, length);
  return internal_compare(range.first, range.second, other.begin(), other.end());
}

template < typename Ch, typename Traits, typename Alloc >
int basic_string< Ch, Traits, Alloc >::compare(ulong pos, ulong length, const basic_string& other,
                                               ulong otherPos, ulong count) const {
  const const_iterator_pair range = range_iterator(pos, length);
  const const_iterator_pair with = other.range_iterator(otherPos, count);
  return internal_compare(range.first, range.second, with.first, with.second);
}

template < typename Ch, typename Traits, typename Alloc >
int basic_string< Ch, Traits, Alloc >::compare(ulong pos, ulong length, const Ch* text,
                                               ulong count) const {
  const const_iterator_pair range = range_iterator(pos, length);
  return internal_compare(range.first, range.second, text, text + compute_length(text, count));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find(const basic_string& other, ulong pos) const {
  pos = get_real_pos_for_begin(pos);
  return found_after(pos, internal_search(begin() + pos, end(), other.begin(), other.end()));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find(const Ch* text, ulong pos, ulong count) const {
  pos = get_real_pos_for_begin(pos);
  return found_after(
      pos, internal_search(begin() + pos, end(), text, text + compute_length(text, count)));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find(Ch c, ulong pos) const {
  const Ch* text = &c;
  pos = get_real_pos_for_begin(pos);
  return found_after(pos, internal_search(begin() + pos, end(), text, text + 1));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::rfind(const basic_string& other, ulong pos) const {
  pos = get_real_pos_for_end(pos);
  return found_before(pos, internal_search(reverse_from(pos), rend(), other.rbegin(), other.rend()),
                      other.mLength);
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::rfind(const Ch* text, ulong pos, ulong count) const {
  pos = get_real_pos_for_end(pos);
  const ulong length = compute_length(text, count);
  return found_before(pos,
                      internal_search(reverse_from(pos), rend(),
                                      rstl::reverse_iterator< const Ch* >(text + length),
                                      rstl::reverse_iterator< const Ch* >(text)),
                      length);
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::rfind(Ch c, ulong pos) const {
  const Ch* text = &c;
  pos = get_real_pos_for_end(pos);
  return found_before(pos, internal_search(reverse_from(pos), rend(), text, text + 1), 1);
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_first_of(const basic_string& other,
                                                       ulong pos) const {
  pos = get_real_pos_for_begin(pos);
  return found_after(pos, internal_search_of(begin() + pos, end(), other.begin(), other.end()));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_first_of(const Ch* text, ulong pos,
                                                       ulong count) const {
  pos = get_real_pos_for_begin(pos);
  return found_after(
      pos, internal_search_of(begin() + pos, end(), text, text + compute_length(text, count)));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_first_of(Ch c, ulong pos) const {
  const Ch* text = &c;
  pos = get_real_pos_for_begin(pos);
  return found_after(pos, internal_search_of(begin() + pos, end(), text, text + 1));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_first_not_of(const basic_string& other,
                                                           ulong pos) const {
  pos = get_real_pos_for_begin(pos);
  return found_after(pos, internal_search_not_of(begin() + pos, end(), other.begin(), other.end()));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_first_not_of(const Ch* text, ulong pos,
                                                           ulong count) const {
  pos = get_real_pos_for_begin(pos);
  return found_after(
      pos, internal_search_not_of(begin() + pos, end(), text, text + compute_length(text, count)));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_first_not_of(Ch c, ulong pos) const {
  const Ch* text = &c;
  pos = get_real_pos_for_begin(pos);
  return found_after(pos, internal_search_not_of(begin() + pos, end(), text, text + 1));
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_last_of(const basic_string& other, ulong pos) const {
  pos = get_real_pos_for_end(pos);
  return found_before(
      pos, internal_search_of(reverse_from(pos), rend(), other.rbegin(), other.rend()), 1);
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_last_of(const Ch* text, ulong pos,
                                                      ulong count) const {
  pos = get_real_pos_for_end(pos);
  const rstl::reverse_iterator< const Ch* > first(text + compute_length(text, count));
  const rstl::reverse_iterator< const Ch* > last(text);
  return found_before(pos, internal_search_of(reverse_from(pos), rend(), first, last), 1);
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_last_of(Ch c, ulong pos) const {
  const Ch* text = &c;
  pos = get_real_pos_for_end(pos);
  return found_before(pos, internal_search_of(reverse_from(pos), rend(), text, text + 1), 1);
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_last_not_of(const basic_string& other,
                                                          ulong pos) const {
  pos = get_real_pos_for_end(pos);
  return found_before(
      pos, internal_search_not_of(reverse_from(pos), rend(), other.rbegin(), other.rend()), 1);
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_last_not_of(const Ch* text, ulong pos,
                                                          ulong count) const {
  pos = get_real_pos_for_end(pos);
  const rstl::reverse_iterator< const Ch* > first(text + compute_length(text, count));
  const rstl::reverse_iterator< const Ch* > last(text);
  return found_before(pos, internal_search_not_of(reverse_from(pos), rend(), first, last), 1);
}

template < typename Ch, typename Traits, typename Alloc >
ulong basic_string< Ch, Traits, Alloc >::find_last_not_of(Ch c, ulong pos) const {
  const Ch* text = &c;
  pos = get_real_pos_for_end(pos);
  return found_before(pos, internal_search_not_of(reverse_from(pos), rend(), text, text + 1), 1);
}

template < typename Ch, typename Traits, typename Alloc >
void basic_string< Ch, Traits, Alloc >::FromStream(CInputStream& in, EStreamFormat format) {
  internal_dereference();
  ::new (static_cast< void* >(this)) basic_string(in, format, get_allocator());
}

template < typename Ch, typename Traits, typename Alloc >
void basic_string< Ch, Traits, Alloc >::PutTo(COutputStream& out, EStreamFormat format) const {
  if (format == kSF_LengthPrefixed) {
    const int length = int(mLength);
    out.WriteInt32(length);
    for (int i = 0; i < length; ++i) {
      WriteCh(out, mData[i]);
    }
  } else if (format == kSF_NullTerminated) {
    for (ulong i = 0;; ++i) {
      const Ch c = mData[i];
      WriteCh(out, c);
      if (c == 0) {
        break;
      }
    }
  }
}

// Wrong for wstring, which only writes 16 bits a character.
template < typename Ch, typename Traits, typename Alloc >
uint basic_string< Ch, Traits, Alloc >::GetPutToSize(EStreamFormat format) const {
  switch (format) {
  case kSF_NullTerminated:
    return sizeof(Ch) + uint(mLength) * sizeof(Ch);
  case kSF_LengthPrefixed:
    return sizeof(int) + uint(mLength) * sizeof(Ch);
  }
  return 0;
}

template < typename Ch, typename Traits, typename Alloc >
void basic_string< Ch, Traits, Alloc >::skip_string_in_stream(CInputStream& in,
                                                              EStreamFormat format) {
  if (format == kSF_LengthPrefixed) {
    in.SkipAhead(ulong(in.ReadInt32()) * sizeof(Ch));
  } else if (format == kSF_NullTerminated) {
    while (ReadCh(in) != 0) {
    }
  }
}

extern template class basic_string< char >;
extern template class basic_string< char16_t >;
extern template class basic_string< wchar_t >;
extern template class basic_string< char, case_insensitive_char_traits< char > >;
extern template class basic_string< char16_t, case_insensitive_char_traits< char16_t > >;
extern template class basic_string< wchar_t, case_insensitive_char_traits< wchar_t > >;

} // namespace rstl
