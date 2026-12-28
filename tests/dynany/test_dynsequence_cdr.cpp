/**
 * @file    test_dynsequence_cdr.cpp
 * @author  Johnny Willemsen
 *
 * @brief   DynSequence extraction with truncated CDR data
 *
 * @copyright Copyright (c) Remedy IT Expertise BV
 */

#include "tao/x11/anytypecode/any_unknown_type.h"
#include "tao/x11/dynamic_any/dynanyfactory.h"

#include "da_testsC.h"

#include <exception>
#include <string>

namespace
{
  DynAnyTests::TestAny
  malformed_sequence_any (bool with_length)
  {
    DynAnyTests::TestAny any;
    Unknown_IDL_Type::ref_type unknown =
      std::make_shared<Unknown_IDL_Type> (DynAnyTests::_tc_test_seq);
    if (with_length)
    {
      TAO_OutputCDR out;
      out.write_ulong (1);
      TAO_InputCDR in (out);
      unknown->_tao_get_cdr () = in;
    }
    any.replace (std::move(unknown));
    return any;
  }

  bool
  rejects_malformed_dynsequence (
      IDL::traits<DynamicAny::DynAnyFactory>::ref_type dynany_factory,
      DynAnyTests::TestAny const& malformed_any)
  {
    try
    {
      dynany_factory->create_dyn_any (malformed_any);
      return false;
    }
    catch (std::exception const& ex)
    {
      if (std::string {ex.what ()} != "MARSHAL")
        return false;
    }

    IDL::traits<DynamicAny::DynAny>::ref_type dynany =
      dynany_factory->create_dyn_any_from_type_code (DynAnyTests::_tc_test_seq);
    IDL::traits<DynamicAny::DynSequence>::ref_type dynsequence =
      IDL::traits<DynamicAny::DynSequence>::narrow (dynany);

    try
    {
      dynsequence->from_any (malformed_any);
      return false;
    }
    catch (DynamicAny::DynAny::InvalidValue const&)
    {
    }

    return true;
  }

}

bool
rejects_truncated_dynsequence (
    IDL::traits<DynamicAny::DynAnyFactory>::ref_type dynany_factory)
{
  return rejects_malformed_dynsequence (dynany_factory, malformed_sequence_any (false)) &&
         rejects_malformed_dynsequence (dynany_factory, malformed_sequence_any (true));
}
