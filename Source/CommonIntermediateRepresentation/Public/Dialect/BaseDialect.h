/*
Copyright 2026 creatorlxd

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/
#pragma once
#include "Dialect.h"

/*!
@ingroup CommonIntermediateRepresentation
@{
*/

namespace SpaceGameEngine::CommonIntermediateRepresentation::Dialects
{
	class COMMON_INTERMEDIATE_REPRESENTATION_API BaseDialect : public Dialect, public DynamicCastHelperForDerived<BaseDialect, Dialect>
	{
	public:
		BaseDialect(Context& context);

		using DynamicCastHelperForDerived<BaseDialect, Dialect>::IsInstance;
	};

	namespace BaseDialectType
	{
		class COMMON_INTERMEDIATE_REPRESENTATION_API VoidType : public Type, public DynamicCastHelperForDerived<VoidType, Type>
		{
		public:
			VoidType(Dialect& dialect);

			using DynamicCastHelperForDerived<VoidType, Type>::IsInstance;
		};

		class COMMON_INTERMEDIATE_REPRESENTATION_API BooleanType : public Type, public DynamicCastHelperForDerived<BooleanType, Type>
		{
		public:
			BooleanType(Dialect& dialect);

			using DynamicCastHelperForDerived<BooleanType, Type>::IsInstance;
		};
	}

	namespace BaseDialectOperationType
	{
	}
}

SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::BaseDialect);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::BaseDialectType::VoidType);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::BaseDialectType::BooleanType);

/*!
@}
*/