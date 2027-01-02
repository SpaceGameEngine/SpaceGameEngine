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
#include "Dialect/FunctionDialect.h"
#include "Utility/Format.hpp"
#include "Context.h"
#include "Dialect/BaseDialect.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;
using namespace SpaceGameEngine::CommonIntermediateRepresentation::Dialects;

FunctionDialect::FunctionDialect(Context& context)
	: Dialect(SGE_STR("Function"), context)
{
	AddOperationType<FunctionDialectOperationType::DefineOperationType>();
	AddOperationType<FunctionDialectOperationType::CallOperationType>();
	AddOperationType<FunctionDialectOperationType::ParameterOperationType>();
	AddOperationType<FunctionDialectOperationType::ReturnOperationType>();
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialect);

bool OperationTypeNotFunctionDefineOperationTypeError::Judge(const OperationType& operation_type)
{
	return !FunctionDialectOperationType::DefineOperationType::IsInstance(operation_type);
}

SpaceGameEngine::String FunctionDialectType::FunctionType::GetTypeName(const Vector<const Type*>& parameter_types, const Vector<const Type*>& return_types)
{
	String parameter_types_str = SGE_STR("(");
	for (auto iter = parameter_types.GetConstBegin(); iter != parameter_types.GetConstEnd(); ++iter)
	{
		if (iter != parameter_types.GetConstBegin())
			parameter_types_str += SGE_STR(", ");
		parameter_types_str += (*iter)->GetName();
	}
	parameter_types_str += SGE_STR(")");

	String return_types_str = SGE_STR("(");
	for (auto iter = return_types.GetConstBegin(); iter != return_types.GetConstEnd(); ++iter)
	{
		if (iter != return_types.GetConstBegin())
			return_types_str += SGE_STR(", ");
		return_types_str += (*iter)->GetName();
	}
	return_types_str += SGE_STR(")");

	return Format(String(SGE_STR("{} -> {}")), parameter_types_str, return_types_str);
}

const SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectType::FunctionType& FunctionDialectType::FunctionType::GetOrAddTypeFromFunctionDefineOperation(Dialect& dialect, const Operation& operation)
{
	SGE_ASSERT(OperationTypeNotFunctionDefineOperationTypeError, operation.GetOperationType());
	const auto& arguments = operation.GetArguments();
	return dialect.AddTypeIfNotExists<FunctionDialectType::FunctionType>(FunctionDialectOperationType::Detail::GetParameterTypesFromBlock(*DynamicCast<BlockValue>(*arguments[1])), FunctionDialectOperationType::Detail::GetReturnValueTypesFromList(*DynamicCast<ListValue>(*arguments[2])).Get());
}

FunctionDialectType::FunctionType::FunctionType(Dialect& dialect, const Vector<const Type*>& parameter_types, const Vector<const Type*>& return_types)
	: Type(GetTypeName(parameter_types, return_types), dialect),
	  m_ParameterTypes(parameter_types),
	  m_ReturnTypes(return_types)
{
}

const SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>& FunctionDialectType::FunctionType::GetParameterTypes() const
{
	return m_ParameterTypes;
}

const SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>& FunctionDialectType::FunctionType::GetReturnTypes() const
{
	return m_ReturnTypes;
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectType::FunctionType);

FunctionDialectOperationType::DefineOperationType::DefineOperationType(Dialect& dialect)
	: OperationType(SGE_STR("Define"), dialect)
{
}

bool FunctionDialectOperationType::DefineOperationType::VerifyArguments(const Vector<const Value*>& arguments) const
{
	if (arguments.GetSize() != 4)
		return false;

	if (!StringValue::IsInstance(*arguments[0]))
		return false;

	if (!BlockValue::IsInstance(*arguments[1]))
		return false;

	auto preturn_types_list_value = DynamicCast<ListValue>(*arguments[2]);
	if (!preturn_types_list_value)
		return false;
	auto given_return_types = Detail::GetReturnValueTypesFromList(*preturn_types_list_value);
	if (!given_return_types.HasValue())
		return false;

	auto pbody_block_value = DynamicCast<BlockValue>(*arguments[3]);
	if (!pbody_block_value)
		return false;
	auto body_block_return_types = Detail::GetReturnValueTypesFromBlock(*pbody_block_value);
	if (!body_block_return_types.HasValue())
		return false;

	if (given_return_types != body_block_return_types.Get().m_First)
		return false;

	return true;
}

bool FunctionDialectOperationType::DefineOperationType::VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const
{
	if (results.GetSize() != 1)
		return false;

	const auto& result_function_type_name = results[0]->GetType().GetName();
	const auto arguments_function_type_name = FunctionDialectType::FunctionType::GetTypeName(Detail::GetParameterTypesFromBlock(*DynamicCast<BlockValue>(*arguments[1])), Detail::GetReturnValueTypesFromList(*DynamicCast<ListValue>(*arguments[2])).Get());

	if (result_function_type_name != arguments_function_type_name)
		return false;

	return true;
}

SpaceGameEngine::Optional<SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> FunctionDialectOperationType::DefineOperationType::InferReturnTypes(const Vector<const Value*>& arguments) const
{
	const auto function_type_name = FunctionDialectType::FunctionType::GetTypeName(Detail::GetParameterTypesFromBlock(*DynamicCast<BlockValue>(*arguments[1])), Detail::GetReturnValueTypesFromList(*DynamicCast<ListValue>(*arguments[2])).Get());
	return Vector<const Type*>({&GetBelongedDialect().GetType(function_type_name)});
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectOperationType::DefineOperationType);

FunctionDialectOperationType::CallOperationType::CallOperationType(Dialect& dialect)
	: OperationType(SGE_STR("Call"), dialect)
{
}

bool FunctionDialectOperationType::CallOperationType::VerifyArguments(const Vector<const Value*>& arguments) const
{
	if (arguments.GetSize() != 2)
		return false;

	const auto pfunction_value = DynamicCast<ReferenceValue>(*arguments[0]);
	if (!pfunction_value)
		return false;
	const auto pfunction_type = DynamicCast<FunctionDialectType::FunctionType>(pfunction_value->GetResultValue().GetType());
	if (!pfunction_type)
		return false;

	const auto argument_list_value = DynamicCast<ListValue>(*arguments[1]);
	if (!argument_list_value)
		return false;
	const auto argument_types = Detail::GetArgumentTypesFromList(*argument_list_value);
	if (!argument_types.HasValue())
		return false;

	if (pfunction_type->GetParameterTypes() != argument_types)
		return false;

	return true;
}

bool FunctionDialectOperationType::CallOperationType::VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const
{
	const auto pfunction_type = DynamicCast<FunctionDialectType::FunctionType>(DynamicCast<ReferenceValue>(*arguments[0])->GetResultValue().GetType());
	return pfunction_type->GetReturnTypes() == Detail::GetTypesFromResult(results);
}

SpaceGameEngine::Optional<SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> FunctionDialectOperationType::CallOperationType::InferReturnTypes(const Vector<const Value*>& arguments) const
{
	const auto pfunction_type = DynamicCast<FunctionDialectType::FunctionType>(DynamicCast<ReferenceValue>(*arguments[0])->GetResultValue().GetType());
	return pfunction_type->GetReturnTypes();
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectOperationType::CallOperationType);

FunctionDialectOperationType::ParameterOperationType::ParameterOperationType(Dialect& dialect)
	: OperationType(SGE_STR("Parameter"), dialect)
{
}

bool FunctionDialectOperationType::ParameterOperationType::VerifyArguments(const Vector<const Value*>& arguments) const
{
	if (arguments.GetSize() != 2)
		return false;

	if (!StringValue::IsInstance(*arguments[0]))
		return false;

	if (!TypeValue::IsInstance(*arguments[1]))
		return false;

	return true;
}

bool FunctionDialectOperationType::ParameterOperationType::VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const
{
	return results.GetSize() == 1 && (&results[0]->GetType()) == (&DynamicCast<TypeValue>(*arguments[1])->GetType());
}

SpaceGameEngine::Optional<SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> FunctionDialectOperationType::ParameterOperationType::InferReturnTypes(const Vector<const Value*>& arguments) const
{
	return Vector<const Type*>({&DynamicCast<TypeValue>(*arguments[1])->GetType()});
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectOperationType::ParameterOperationType);

FunctionDialectOperationType::ReturnOperationType::ReturnOperationType(Dialect& dialect)
	: OperationType(SGE_STR("Return"), dialect)
{
}

bool FunctionDialectOperationType::ReturnOperationType::VerifyArguments(const Vector<const Value*>& arguments) const
{
	for (auto iter = arguments.GetConstBegin(); iter != arguments.GetConstEnd(); ++iter)
	{
		if (!ReferenceValue::IsInstance(**iter))
			return false;
	}
	return true;
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectOperationType::ReturnOperationType);

Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*> FunctionDialectOperationType::Detail::GetParameterTypesFromBlock(const BlockValue& block)
{
	Vector<const Type*> result;
	const auto& operations = block.GetOperations();
	for (auto iter = operations.GetConstBegin(); iter != operations.GetConstEnd(); ++iter)
	{
		const auto& operation = *iter;
		if (ParameterOperationType::IsInstance(operation.GetOperationType()))
			result.PushBack(&operation.GetResults()[0]->GetType());
	}
	return result;
}

Optional<Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> FunctionDialectOperationType::Detail::GetReturnValueTypesFromList(const ListValue& list)
{
	Vector<const Type*> result;
	for (auto iter = list.GetValues().GetConstBegin(); iter != list.GetValues().GetConstEnd(); ++iter)
	{
		auto ptype_value = DynamicCast<const TypeValue>(**iter);
		if (!ptype_value)
			return OptionalTag::EmptyOptional;
		result.PushBack(&ptype_value->GetType());
	}
	return result;
}

Optional<Pair<Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>, bool>> FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(const BlockValue& block)
{
	Vector<const Type*> result;
	bool has_return_operation = false;
	const auto& operations = block.GetOperations();
	for (auto iter = operations.GetConstBegin(); iter != operations.GetConstEnd(); ++iter)
	{
		const auto& operation = *iter;
		if (ReturnOperationType::IsInstance(operation.GetOperationType()))
		{
			Vector<const Type*> return_types;
			const auto& arguments = operation.GetArguments();
			for (auto arg_iter = arguments.GetConstBegin(); arg_iter != arguments.GetConstEnd(); ++arg_iter)
			{
				const auto preference_value = DynamicCast<ReferenceValue>(**arg_iter);
				SGE_ASSERT(NullPointerError, preference_value);	   // The argument of return operation should be ReferenceValue.
				return_types.PushBack(&preference_value->GetResultValue().GetType());
			}
			if (has_return_operation)
			{
				if (result != return_types)
					return OptionalTag::EmptyOptional;	  // If there are multiple return operations with different return types, return an empty optional.
			}
			else
			{
				result = std::move(return_types);
				has_return_operation = true;
			}
		}
		else
		{
			auto get_runnable_block_interface = operation.GetOperationType().QueryInterface<GetRunnableBlockOperationTypeInterface>();
			if (get_runnable_block_interface)
			{
				auto runnable_blocks = get_runnable_block_interface->GetRunnableBlocks(operation);
				for (auto biter = runnable_blocks.GetConstBegin(); biter != runnable_blocks.GetConstEnd(); ++biter)
				{
					auto block_return_types = GetReturnValueTypesFromBlock(**biter);
					if (!block_return_types.HasValue())
						return OptionalTag::EmptyOptional;
					if (block_return_types.Get().m_Second)	  // has explicit return operation
					{
						if (has_return_operation)
						{
							if (result != block_return_types.Get().m_First)
								return OptionalTag::EmptyOptional;	  // If there are multiple return operations with different return types, return an empty optional.
						}
						else
						{
							result = std::move(block_return_types.Get().m_First);
							has_return_operation = true;
						}
					}
				}
			}
		}
	}
	return Pair<Vector<const Type*>, bool>(std::move(result), has_return_operation);
}

Optional<Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> FunctionDialectOperationType::Detail::GetArgumentTypesFromList(const ListValue& list)
{
	Vector<const Type*> result;
	for (auto iter = list.GetValues().GetConstBegin(); iter != list.GetValues().GetConstEnd(); ++iter)
	{
		auto preference_value = DynamicCast<const ReferenceValue>(**iter);
		if (!preference_value)
			return OptionalTag::EmptyOptional;
		result.PushBack(&preference_value->GetResultValue().GetType());
	}
	return result;
}

Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*> FunctionDialectOperationType::Detail::GetTypesFromResult(const Vector<const ResultValue*>& results)
{
	Vector<const Type*> result;
	for (auto iter = results.GetConstBegin(); iter != results.GetConstEnd(); ++iter)
		result.PushBack(&(*iter)->GetType());
	return result;
}
