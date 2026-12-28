/**
 * @file    test_cdr_extract.cpp
 * @author  Johnny Willemsen
 *
 * @brief   Sequence extraction with a length exceeding the available data
 *
 * @copyright Copyright (c) Remedy IT Expertise BV
 */
#include "tao/CDR.h"
#include "tao/x11/sequence_cdr_t.h"

namespace
{
  /// Counts constructions, so that we can detect an early allocation
  struct Element
  {
    static uint32_t constructed;
    uint8_t value {};
    Element () { ++constructed; }
  };

  uint32_t Element::constructed {};

  struct Empty
  {
  };

  bool operator>> (TAO_InputCDR& strm, Element& el)
  {
    return strm.read_octet (el.value);
  }

  bool operator>> (TAO_InputCDR&, Empty&)
  {
    return true;
  }

  struct FixedWidthStream
  {
    bool operator>> (uint32_t& value)
    {
      value = 3;
      return true;
    }

    size_t length () const
    {
      return 8;
    }

    bool read_long_array (int32_t*, uint32_t)
    {
      this->read_array_called = true;
      return false;
    }

    bool read_array_called {};
  };

  bool rejects_truncated_long_sequence ()
  {
    FixedWidthStream strm;
    std::vector<int32_t> seq;
    return !TAO_VERSIONED_NAMESPACE_NAME::taox11_sequence_cdr<int32_t>::extract (strm, seq) &&
           !strm.read_array_called;
  }

  template <typename T, typename SEQ>
  bool extract (uint32_t length, uint32_t octets, SEQ& seq);

  bool accepts_zero_size_sequence ()
  {
    std::vector<Empty> seq;
    return extract<Empty> (3, 0, seq) && seq.size () == 3 &&
           !extract<Empty> (TAO_VERSIONED_NAMESPACE_NAME::taox11_max_zero_size_sequence_length + 1,
                            0, seq) && seq.size () == 3;
  }

  /// Extract a sequence from a stream with @a length as sequence length
  /// followed by @a octets octets of data
  template <typename T, typename SEQ>
  bool extract (uint32_t length, uint32_t octets, SEQ& seq)
  {
    TAO_OutputCDR out;
    out.write_ulong (length);
    for (uint32_t i = 0; i < octets; ++i)
      out.write_octet (1);
    TAO_InputCDR in (out);
    return TAO_VERSIONED_NAMESPACE_NAME::taox11_sequence_cdr<T>::extract (in, seq);
  }

  /// A truncated sequence must be rejected and leave the target untouched
  template <typename T>
  bool rejects_truncated ()
  {
    std::vector<T> seq (1);
    TAOX11_IDL::bounded_vector<T, 2000> bounded_seq (1);
    return !extract<T> (1000, 0, seq) && seq.size () == 1 &&
           !extract<T> (1000, 8, seq) && seq.size () == 1 &&
           !extract<T> (1000, 0, bounded_seq) && bounded_seq.size () == 1 &&
           !extract<T> (1000, 8, bounded_seq) && bounded_seq.size () == 1;
  }
}

bool
test_cdr_extract ()
{
  std::vector<Element> seq;
  TAOX11_IDL::bounded_vector<Element, 2000> bounded_seq;

  // No element may be constructed when the length exceeds the available data
  if (extract<Element> (1000, 999, seq) ||
      extract<Element> (1000, 999, bounded_seq) ||
      Element::constructed != 0)
    return false;

  // Exactly enough data, and an empty sequence, must still be accepted
  if (!extract<Element> (1000, 1000, seq) || seq.size () != 1000 ||
      !extract<Element> (1000, 1000, bounded_seq) || bounded_seq.size () != 1000 ||
      !extract<Element> (0, 0, seq) || !seq.empty ())
    return false;

  return rejects_truncated<char> () &&
         rejects_truncated<bool> () &&
         rejects_truncated<uint8_t> () &&
         rejects_truncated<wchar_t> () &&
         rejects_truncated<int8_t> () &&
         rejects_truncated<int16_t> () &&
         rejects_truncated<uint16_t> () &&
         rejects_truncated<int32_t> () &&
         rejects_truncated<uint32_t> () &&
         rejects_truncated<int64_t> () &&
         rejects_truncated<uint64_t> () &&
         rejects_truncated<float> () &&
         rejects_truncated<double> () &&
         rejects_truncated<long double> () &&
         rejects_truncated_long_sequence () &&
         accepts_zero_size_sequence ();
}
