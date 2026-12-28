#--------------------------------------------------------------------
# @file    sequence_validation.rb
#
# @brief   Validation for unsupported sequence element types
#
# @copyright Copyright (c) Remedy IT Expertise BV
#--------------------------------------------------------------------
require 'ridlbe/c++11/writerbase'

module IDL
  module Cxx11
    # Validate that generated sequence CDR code can establish a bound on the
    # input consumed by every element. A sequence with a zero-size element
    # cannot do that, and is therefore not supported by TAOX11 yet.
    class SequenceValidationWriter < CxxCodeWriterBase
      def initialize(output = STDOUT, opts = {})
        super
        self.disable_scope_tracking = true
      end

      def visit_typedef(node)
        validate_type(node.idltype)
      end

      def visit_operation(node)
        validate_type(node.idltype)
        node.params.each { |param| validate_type(param.idltype) }
      end

      def visit_attribute(node)
        validate_type(node.idltype)
      end

      def visit_valuebox(node)
        validate_type(node.idltype)
      end

      def enter_valuetype(node)
        node.state_members.each { |member| validate_type(member.idltype) }
      end

      def enter_struct(node)
        validate_members(node)
      end

      alias enter_exception enter_struct

      def enter_union(node)
        validate_members(node)
      end

      private

      def validate_members(node)
        node.members.each { |member| validate_type(member.idltype) }
      end

      def validate_type(idltype)
        idltype = idltype.resolved_type

        case idltype
        when IDL::Type::Sequence
          if zero_cdr_size?(idltype.basetype)
            IDL.fatal(
              "ERROR: sequence<#{idltype.basetype.typename}> has a zero-size element type, " \
              'which TAOX11 does not support')
          end
          validate_type(idltype.basetype)
        when IDL::Type::Array
          validate_type(idltype.basetype)
        end
      end

      def zero_cdr_size?(idltype, visited = [])
        idltype = idltype.resolved_type
        return zero_cdr_size?(idltype.basetype, visited) if idltype.is_a?(IDL::Type::Array)
        return false unless idltype.is_a?(IDL::Type::Struct)

        node = idltype.node
        return false if visited.include?(node)

        visited << node
        base_is_empty = node.base.nil? || zero_cdr_size?(node.base.idltype, visited)
        members_are_empty = node.members.all? do |member|
          member.annotations[:optional].first.nil? && zero_cdr_size?(member.idltype, visited)
        end
        visited.pop
        base_is_empty && members_are_empty
      end
    end
  end
end
