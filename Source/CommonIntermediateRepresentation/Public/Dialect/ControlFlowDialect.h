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
#include "Value.h"

/*!
@ingroup CommonIntermediateRepresentation
@{
*/

namespace SpaceGameEngine::CommonIntermediateRepresentation::Dialects
{
	class COMMON_INTERMEDIATE_REPRESENTATION_API ControlFlowDialect : public Dialect, public DynamicCastHelperForDerived<ControlFlowDialect, Dialect>
	{
	public:
		ControlFlowDialect(Context& context);

		using DynamicCastHelperForDerived<ControlFlowDialect, Dialect>::IsInstance;
	};

	namespace ControlFlowDialectType
	{
	}

	namespace ControlFlowDialectOperationType
	{
		class COMMON_INTERMEDIATE_REPRESENTATION_API IfOperationType : public OperationType,
																	   public DynamicCastHelperForDerived<IfOperationType, OperationType>,
																	   public Interfaces<IfOperationType, InferReturnTypeOperationTypeInterface, GetRunnableBlockOperationTypeInterface>
		{
		public:
			IfOperationType(Dialect& dialect);

			virtual bool VerifyArguments(const Vector<const Value*>& arguments) const override;
			virtual bool VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const override;

			virtual Optional<Vector<const Type*>> InferReturnTypes(const Vector<const Value*>& arguments) const override;

			virtual Vector<const BlockValue*> GetRunnableBlocks(const Operation& operation) const override;

			using DynamicCastHelperForDerived<IfOperationType, OperationType>::IsInstance;
		};

		class COMMON_INTERMEDIATE_REPRESENTATION_API WhileOperationType : public OperationType,
																		  public DynamicCastHelperForDerived<WhileOperationType, OperationType>,
																		  public Interfaces<WhileOperationType, InferReturnTypeOperationTypeInterface, GetRunnableBlockOperationTypeInterface>
		{
		public:
			WhileOperationType(Dialect& dialect);

			virtual bool VerifyArguments(const Vector<const Value*>& arguments) const override;
			virtual bool VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const override;

			virtual Optional<Vector<const Type*>> InferReturnTypes(const Vector<const Value*>& arguments) const override;

			virtual Vector<const BlockValue*> GetRunnableBlocks(const Operation& operation) const override;

			using DynamicCastHelperForDerived<WhileOperationType, OperationType>::IsInstance;
		};

		class COMMON_INTERMEDIATE_REPRESENTATION_API YieldOperationType : public OperationType, public DynamicCastHelperForDerived<YieldOperationType, OperationType>
		{
		public:
			YieldOperationType(Dialect& dialect);

			/*!
			@brief All arguments should be the ReferenceValue.
			*/
			virtual bool VerifyArguments(const Vector<const Value*>& arguments) const override;

			using DynamicCastHelperForDerived<YieldOperationType, OperationType>::IsInstance;
		};

		namespace Detail
		{
			/*!
			@brief Get the types of values yielded from a block. If the block has no top-level yield operation, return an empty vector. The valid block should not have multiple top-level yield operations, in that case, the result will be an empty optional.
			*/
			COMMON_INTERMEDIATE_REPRESENTATION_API Optional<Vector<const Type*>> GetYieldValueTypesFromBlock(const BlockValue& block);
		}
	}
}

SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::ControlFlowDialect);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::ControlFlowDialectOperationType::IfOperationType);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::ControlFlowDialectOperationType::WhileOperationType);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::ControlFlowDialectOperationType::YieldOperationType);
/*!
@}
*/