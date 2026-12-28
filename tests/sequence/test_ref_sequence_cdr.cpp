/**
 * @file    test_ref_sequence_cdr.cpp
 * @author  Johnny Willemsen
 *
 * @brief   Reference sequence extraction with truncated CDR data
 *
 * @copyright Copyright (c) Remedy IT Expertise BV
 */

#include "tao/CDR.h"
#include "tao/Invocation_Adapter.h"
#include "tao/Object_T.h"

#include "tao/x11/basic_arguments.h"
#include "tao/x11/sequence_cdr_t.h"

#include "tao/x11/objproxy.h"
#include "tao/x11/exception_macros.h"
#include "tao/x11/stub_arg_traits.h"

#include "tao/x11/PolicyC.h"
#include "tao/x11/PolicyP.h"
#include "tao/x11/anytypecode/typecode_impl.h"

namespace
{
  void
  write_truncated_sequence (TAO_OutputCDR& out)
  {
    out.write_ulong (1000);
    for (uint32_t i = 0; i < 8; ++i)
      out.write_octet (1);
  }

  bool
  rejects_truncated_policy_sequence ()
  {
    TAO_OutputCDR out;
    write_truncated_sequence (out);

    TAO_InputCDR in (out);
    std::vector<TAOX11_NAMESPACE::IDL::traits<TAOX11_NAMESPACE::CORBA::Policy>::ref_type> seq (1);
    return !TAO_VERSIONED_NAMESPACE_NAME::demarshal_TAOX11_NAMESPACE_CORBA_Policy_sequence (
        in, seq, 0) && seq.size () == 1;
  }

  bool
  rejects_truncated_typecode_sequence ()
  {
    TAO_OutputCDR out;
    write_truncated_sequence (out);

    TAO_InputCDR in (out);
    std::vector<TAOX11_NAMESPACE::IDL::traits<TAOX11_NAMESPACE::CORBA::TypeCode>::ref_type> seq (1);
    return !TAO_VERSIONED_NAMESPACE_NAME::demarshal_TAOX11_NAMESPACE_CORBA_TypeCode_sequence (
        in, seq, 0) && seq.size () == 1;
  }
}

bool
test_ref_sequence_cdr ()
{
  return rejects_truncated_policy_sequence () &&
         rejects_truncated_typecode_sequence ();
}
