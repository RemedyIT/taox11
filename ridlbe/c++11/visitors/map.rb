#--------------------------------------------------------------------
# @file    map.rb
# @author  Johnny Willemsen
#
# @brief   visitor class(es)
#
# @copyright Copyright (c) Remedy IT Expertise BV
#--------------------------------------------------------------------

module IDL
  module Cxx11
    class MapVisitor < NodeVisitorBase
      def is_bounded?
        !self._resolved_idltype.size.nil?
      end

      def bound
        self._resolved_idltype.size.to_i
      end

      def scoped_key_traits_cxx_typename
        self._resolved_idltype.key_traits_cxx_typename
      end

      def scoped_value_traits_cxx_typename
        self._resolved_idltype.value_traits_cxx_typename
      end

      # IDL4 maps have no CORBA TypeCode representation yet. The map TypeCode
      # is rendered with the sequence TypeCode template which needs an element
      # TypeCode; report a clear error instead of failing on a missing method.
      def basetype_scoped_cxx_typecode
        IDL.fatal("ERROR: TypeCode/Any generation is not supported for IDL4 map #{node.scoped_name}; " +
                  'use -St and -Sa to suppress TypeCode and Any support')
      end

      # template mapping

      map_template :typecode, :typecode
      map_template :tao_typecode, :sequence_typecode

      protected

      def _idltype
        @idl_type ||= IDL::Type::ScopedName.new(node)
      end

      def _resolved_idltype
        @resolved_idltype ||= self._idltype.resolved_type
      end
    end
  end
end
