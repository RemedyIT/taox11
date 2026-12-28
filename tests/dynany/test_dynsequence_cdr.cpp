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

bool
rejects_truncated_dynsequence (
    TAOX11_NAMESPACE::IDL::traits<TAOX11_NAMESPACE::DynamicAny::DynAnyFactory>::ref_type dynany_factory)
{
  TAOX11_NAMESPACE::CORBA::Any malformed_any;
  malformed_any.replace (
      std::make_shared<TAOX11_NAMESPACE::Unknown_IDL_Type> (
          DynAnyTests::_tc_test_seq));

  try
  {
    dynany_factory->create_dyn_any (malformed_any);
    return false;
  }
  catch (TAOX11_NAMESPACE::DynamicAny::DynAny::InvalidValue const&)
  {
  }

  TAOX11_NAMESPACE::IDL::traits<TAOX11_NAMESPACE::DynamicAny::DynAny>::ref_type dynany =
    dynany_factory->create_dyn_any_from_type_code (DynAnyTests::_tc_test_seq);
  TAOX11_NAMESPACE::IDL::traits<TAOX11_NAMESPACE::DynamicAny::DynSequence>::ref_type dynsequence =
    TAOX11_NAMESPACE::IDL::traits<TAOX11_NAMESPACE::DynamicAny::DynSequence>::narrow (dynany);

  try
  {
    dynsequence->from_any (malformed_any);
    return false;
  }
  catch (TAOX11_NAMESPACE::DynamicAny::DynAny::InvalidValue const&)
  {
  }

  return true;
}
