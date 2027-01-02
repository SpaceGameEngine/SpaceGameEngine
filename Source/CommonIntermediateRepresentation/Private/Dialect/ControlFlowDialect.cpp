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
#include "Dialect/ControlFlowDialect.h"
#include "Dialect/BaseDialect.h"
#include "Context.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;
using namespace SpaceGameEngine::CommonIntermediateRepresentation::Dialects;

ControlFlowDialect::ControlFlowDialect(Context& context)
	: Dialect(SGE_STR("ControlFlow"), context)
{
	AddOperationType<ControlFlowDialectOperationType::IfOperationType>();
	AddOperationType<ControlFlowDialectOperationType::WhileOperationType>();
	AddOperationType<ControlFlowDialectOperationType::YieldOperationType>();
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::ControlFlowDialect);

ControlFlowDialectOperationType::IfOperationType::IfOperationType(Dialect& dialect)
	: OperationType(SGE_STR("If"), dialect)
{
}

bool ControlFlowDialectOperationType::IfOperationType::VerifyArguments(const Vector<const Value*>& arguments) const
{
	auto arguments_size = arguments.GetSize();
	if (arguments_size != 2 && arguments_size != 3)
		return false;

	const auto pcondition_value = DynamicCast<ReferenceValue>(*arguments[0]);
	if (!pcondition_value)
		return false;
	if (!BaseDialectType::BooleanType::IsInstance(pcondition_value->GetResultValue().GetType()))
		return false;

	const auto pthen_block_value = DynamicCast<BlockValue>(*arguments[1]);
	if (!pthen_block_value)
		return false;
	if (!pthen_block_value->Verify())
		return false;
	auto then_block_yield_value_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(*pthen_block_value);
	if (!then_block_yield_value_types.HasValue())
		return false;

	if (arguments_size == 3)	// have else
	{
		auto pelse_block_value = DynamicCast<BlockValue>(*arguments[2]);
		if (!pelse_block_value)
			return false;
		if (!pelse_block_value->Verify())
			return false;
		auto else_block_yield_value_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(*pelse_block_value);
		if (!else_block_yield_value_types.HasValue())
			return false;
		if (then_block_yield_value_types != else_block_yield_value_types)
			return false;
	}

	return true;
}

bool ControlFlowDialectOperationType::IfOperationType::VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const
{
	auto then_block_yield_value_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(*DynamicCast<BlockValue>(*arguments[1])).Get();
	if (results.GetSize() != then_block_yield_value_types.GetSize())
		return false;
	for (SizeType i = 0; i < results.GetSize(); ++i)
	{
		if (&results[i]->GetType() != then_block_yield_value_types[i])
			return false;
	}
	return true;
}

SpaceGameEngine::Optional<SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> ControlFlowDialectOperationType::IfOperationType::InferReturnTypes(const Vector<const Value*>& arguments) const
{
	return ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(*DynamicCast<BlockValue>(*arguments[1]));
}

SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::BlockValue*> ControlFlowDialectOperationType::IfOperationType::GetRunnableBlocks(const Operation& operation) const
{
	const auto& arguments = operation.GetArguments();
	if (arguments.GetSize() == 3)	 // have else
		return {DynamicCast<BlockValue>(*arguments[1]),
				DynamicCast<BlockValue>(*arguments[2])};
	else
		return {DynamicCast<BlockValue>(*arguments[1])};
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::ControlFlowDialectOperationType::IfOperationType);

ControlFlowDialectOperationType::WhileOperationType::WhileOperationType(Dialect& dialect)
	: OperationType(SGE_STR("While"), dialect)
{
}

bool ControlFlowDialectOperationType::WhileOperationType::VerifyArguments(const Vector<const Value*>& arguments) const
{
	if (arguments.GetSize() != 2)
		return false;

	const auto pcondition_value = DynamicCast<ReferenceValue>(*arguments[0]);
	if (!pcondition_value)
		return false;
	if (!BaseDialectType::BooleanType::IsInstance(pcondition_value->GetResultValue().GetType()))
		return false;

	const auto pbody_block_value = DynamicCast<BlockValue>(*arguments[1]);
	if (!pbody_block_value)
		return false;
	if (!pbody_block_value->Verify())
		return false;
	auto body_block_yield_value_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(*pbody_block_value);
	if (!body_block_yield_value_types.HasValue())
		return false;

	return true;
}

bool ControlFlowDialectOperationType::WhileOperationType::VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const
{
	auto body_block_yield_value_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(*DynamicCast<BlockValue>(*arguments[1])).Get();
	if (results.GetSize() != body_block_yield_value_types.GetSize())
		return false;
	for (SizeType i = 0; i < results.GetSize(); ++i)
	{
		if (&results[i]->GetType() != body_block_yield_value_types[i])
			return false;
	}
	return true;
}

SpaceGameEngine::Optional<SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> ControlFlowDialectOperationType::WhileOperationType::InferReturnTypes(const Vector<const Value*>& arguments) const
{
	return ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(*DynamicCast<BlockValue>(*arguments[1]));
}

SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::BlockValue*> ControlFlowDialectOperationType::WhileOperationType::GetRunnableBlocks(const Operation& operation) const
{
	return {DynamicCast<BlockValue>(*operation.GetArguments()[1])};
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::ControlFlowDialectOperationType::WhileOperationType);

ControlFlowDialectOperationType::YieldOperationType::YieldOperationType(Dialect& dialect)
	: OperationType(SGE_STR("Yield"), dialect)
{
}

bool ControlFlowDialectOperationType::YieldOperationType::VerifyArguments(const Vector<const Value*>& arguments) const
{
	for (auto iter = arguments.GetConstBegin(); iter != arguments.GetConstEnd(); ++iter)
	{
		if (!ReferenceValue::IsInstance(**iter))
			return false;
	}
	return true;
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::ControlFlowDialectOperationType::YieldOperationType);

Optional<SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(const BlockValue& block)
{
	Vector<const Type*> result;
	bool has_yield_operation = false;
	const auto& operations = block.GetOperations();
	for (auto iter = operations.GetConstBegin(); iter != operations.GetConstEnd(); ++iter)
	{
		const auto& operation = *iter;
		if (YieldOperationType::IsInstance(operation.GetOperationType()))
		{
			if (has_yield_operation)
				return OptionalTag::EmptyOptional;	  // If there are multiple yield operations, return an empty optional.
			has_yield_operation = true;
			const auto& arguments = operation.GetArguments();
			for (auto arg_iter = arguments.GetConstBegin(); arg_iter != arguments.GetConstEnd(); ++arg_iter)
			{
				const auto preference_value = DynamicCast<ReferenceValue>(**arg_iter);
				SGE_ASSERT(NullPointerError, preference_value);	   // The argument of yield operation should be ReferenceValue.
				result.PushBack(&preference_value->GetResultValue().GetType());
			}
		}
	}
	return result;
}
