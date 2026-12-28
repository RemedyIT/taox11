#--------------------------------------------------------------------
# @file    sequence_validation.rb
# @author  Johnny Willemsen
#
# @brief   Validation for unsupported sequence element types
#
# @copyright Copyright (c) Remedy IT Expertise BV
#--------------------------------------------------------------------
require 'ridlbe/c++11/writerbase'

module IDL
  module Cxx11
    # Validate that generated sequence CDR code can establish a bound on the
    # input consumed by every element. An unbounded sequence of empty structs
    # has a length on the wire but no per-element CDR data. The remaining CDR
    # bytes therefore cannot bound its allocation, so TAOX11 does not support
    # zero-size sequence element types until it has suitable resource limits.
    class SequenceValidationWriter < CxxCodeWriterBase
      def initialize(output = STDOUT, opts = {})
        super
        self.disable_scope_tracking = true
        @zero_cdr_sizes = {}
        @zero_cdr_sizes_in_progress = {}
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
        when IDL::Type::Map
          validate_type(idltype.keytype)
          validate_type(idltype.valuetype)
        end
      end

      def zero_cdr_size?(idltype)
        idltype = idltype.resolved_type
        return zero_cdr_size?(idltype.basetype) if idltype.is_a?(IDL::Type::Array)
        return false unless idltype.is_a?(IDL::Type::Struct)

        node = idltype.node
        return false unless node.is_defined?
        return @zero_cdr_sizes[node] if @zero_cdr_sizes.key?(node)
        return false if @zero_cdr_sizes_in_progress.key?(node)

        @zero_cdr_sizes_in_progress[node] = true
        begin
          base_is_empty = node.base.nil? || zero_cdr_size?(node.base.idltype)
          members_are_empty = node.members.all? do |member|
            member.annotations[:optional].first.nil? && zero_cdr_size?(member.idltype)
          end
          @zero_cdr_sizes[node] = base_is_empty && members_are_empty
        ensure
          @zero_cdr_sizes_in_progress.delete(node)
        end
      end
    end
  end
end
