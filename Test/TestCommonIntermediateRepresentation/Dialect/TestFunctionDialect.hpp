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
#include "Dialect/FunctionDialect.h"
#include "Dialect/ControlFlowDialect.h"
#include "Dialect/BaseDialect.h"
#include "Context.h"
#include "Value.h"
#include "gtest/gtest.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;
using namespace SpaceGameEngine::CommonIntermediateRepresentation::Dialects;

inline Operation BuildReturnOperationForTestFunctionDialect(OperationType& return_operation_type, const Vector<ResultValue*>& values)
{
	OperationBuilder builder(return_operation_type);
	for (auto iter = values.GetConstBegin(); iter != values.GetConstEnd(); ++iter)
		builder.AddArgument<ReferenceValue>(**iter);
	return builder.Build();
}

// Each element of `returns` produces one return operation in the returned list.
inline List<Operation> MakeReturnOperationsForTestFunctionDialect(OperationType& return_operation_type, const Vector<Vector<ResultValue*>>& returns)
{
	List<Operation> operations;
	for (auto iter = returns.GetConstBegin(); iter != returns.GetConstEnd(); ++iter)
		operations.EmplaceBack(BuildReturnOperationForTestFunctionDialect(return_operation_type, *iter));
	return operations;
}

inline Operation BuildParameterOperationForTestFunctionDialect(OperationType& parameter_operation_type, const String& name, Type& type)
{
	return OperationBuilder(parameter_operation_type)
		.AddArgument<StringValue>(name)
		.AddArgument<TypeValue>(type)
		.InferReturnValues()
		.Build();
}

inline List<Operation> MakeParameterOperationsForTestFunctionDialect(OperationType& parameter_operation_type, const Vector<Pair<String, Type*>>& parameters)
{
	List<Operation> operations;
	for (auto iter = parameters.GetConstBegin(); iter != parameters.GetConstEnd(); ++iter)
		operations.EmplaceBack(BuildParameterOperationForTestFunctionDialect(parameter_operation_type, iter->m_First, *iter->m_Second));
	return operations;
}

class TypeForTestFunctionDialect : public Type, public DynamicCastHelperForDerived<TypeForTestFunctionDialect, Type>
{
public:
	friend class Dialect;

	inline TypeForTestFunctionDialect(Dialect& dialect)
		: Type(SGE_STR("TypeForTestFunctionDialect"), dialect)
	{
	}

	using DynamicCastHelperForDerived<TypeForTestFunctionDialect, Type>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, TypeForTestFunctionDialect);
SGE_DEFINE_TYPE_ID(, TypeForTestFunctionDialect);

// provides a type which is different from the types in BaseDialect
class DialectForTestFunctionDialect : public Dialect, public DynamicCastHelperForDerived<DialectForTestFunctionDialect, Dialect>
{
public:
	friend class Context;

	inline DialectForTestFunctionDialect(Context& context)
		: Dialect(SGE_STR("DialectForTestFunctionDialect"), context)
	{
		AddType<TypeForTestFunctionDialect>();
	}

	using DynamicCastHelperForDerived<DialectForTestFunctionDialect, Dialect>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, DialectForTestFunctionDialect);
SGE_DEFINE_TYPE_ID(, DialectForTestFunctionDialect);

TEST(FunctionDialect, ConstructionTest)
{
	Context context;
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();

	ASSERT_EQ(dialect.GetName(), SGE_STR("Function"));
	ASSERT_EQ(&dialect.GetBelongedContext(), &context);
	ASSERT_TRUE(context.HasDialectByName(SGE_STR("Function")));
	ASSERT_EQ(&context.GetDialectByName(SGE_STR("Function")), &dialect);
}

TEST(FunctionDialect, OperationTypesTest)
{
	Context context;
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();

	ASSERT_TRUE(dialect.HasOperationType<FunctionDialectOperationType::DefineOperationType>());
	ASSERT_TRUE(dialect.HasOperationType<FunctionDialectOperationType::CallOperationType>());
	ASSERT_TRUE(dialect.HasOperationType<FunctionDialectOperationType::ParameterOperationType>());
	ASSERT_TRUE(dialect.HasOperationType<FunctionDialectOperationType::ReturnOperationType>());
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("Define")));
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("Call")));
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("Parameter")));
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("Return")));
	ASSERT_FALSE(dialect.HasOperationTypeByName(SGE_STR("None")));

	OperationType& define_operation_type = dialect.GetOperationType<FunctionDialectOperationType::DefineOperationType>();
	OperationType& call_operation_type = dialect.GetOperationType<FunctionDialectOperationType::CallOperationType>();
	OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();
	OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();

	ASSERT_EQ(define_operation_type.GetName(), SGE_STR("Define"));
	ASSERT_EQ(call_operation_type.GetName(), SGE_STR("Call"));
	ASSERT_EQ(parameter_operation_type.GetName(), SGE_STR("Parameter"));
	ASSERT_EQ(return_operation_type.GetName(), SGE_STR("Return"));
	ASSERT_EQ(&define_operation_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&call_operation_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&parameter_operation_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&return_operation_type.GetBelongedDialect(), &dialect);

	ASSERT_TRUE(FunctionDialectOperationType::DefineOperationType::IsInstance(define_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::DefineOperationType::IsInstance(call_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::DefineOperationType::IsInstance(parameter_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::DefineOperationType::IsInstance(return_operation_type));
	ASSERT_TRUE(FunctionDialectOperationType::CallOperationType::IsInstance(call_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::CallOperationType::IsInstance(define_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::CallOperationType::IsInstance(parameter_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::CallOperationType::IsInstance(return_operation_type));
	ASSERT_TRUE(FunctionDialectOperationType::ParameterOperationType::IsInstance(parameter_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::ParameterOperationType::IsInstance(define_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::ParameterOperationType::IsInstance(call_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::ParameterOperationType::IsInstance(return_operation_type));
	ASSERT_TRUE(FunctionDialectOperationType::ReturnOperationType::IsInstance(return_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::ReturnOperationType::IsInstance(define_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::ReturnOperationType::IsInstance(call_operation_type));
	ASSERT_FALSE(FunctionDialectOperationType::ReturnOperationType::IsInstance(parameter_operation_type));
	ASSERT_EQ(define_operation_type.GetTypeId(), GetTypeId<FunctionDialectOperationType::DefineOperationType>());
	ASSERT_EQ(call_operation_type.GetTypeId(), GetTypeId<FunctionDialectOperationType::CallOperationType>());
	ASSERT_EQ(parameter_operation_type.GetTypeId(), GetTypeId<FunctionDialectOperationType::ParameterOperationType>());
	ASSERT_EQ(return_operation_type.GetTypeId(), GetTypeId<FunctionDialectOperationType::ReturnOperationType>());

	ASSERT_TRUE(define_operation_type.HasInterface<InferReturnTypeOperationTypeInterface>());
	ASSERT_TRUE(call_operation_type.HasInterface<InferReturnTypeOperationTypeInterface>());
	ASSERT_TRUE(parameter_operation_type.HasInterface<InferReturnTypeOperationTypeInterface>());
	ASSERT_FALSE(return_operation_type.HasInterface<InferReturnTypeOperationTypeInterface>());

	ASSERT_FALSE(define_operation_type.HasInterface<GetRunnableBlockOperationTypeInterface>());
	ASSERT_FALSE(call_operation_type.HasInterface<GetRunnableBlockOperationTypeInterface>());
	ASSERT_FALSE(parameter_operation_type.HasInterface<GetRunnableBlockOperationTypeInterface>());
	ASSERT_FALSE(return_operation_type.HasInterface<GetRunnableBlockOperationTypeInterface>());
}

TEST(FunctionDialect, DynamicCastTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<FunctionDialect>();

	ASSERT_TRUE(FunctionDialect::IsInstance(dialect));
	ASSERT_EQ(DynamicCast<FunctionDialect>(dialect), &dialect);
	ASSERT_EQ(dialect.GetTypeId(), GetTypeId<FunctionDialect>());
}

TEST(OperationTypeNotFunctionDefineOperationTypeError, JudgeTest)
{
	Context context;
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	ControlFlowDialect& control_flow_dialect = context.AddDialect<ControlFlowDialect>();

	ASSERT_FALSE(OperationTypeNotFunctionDefineOperationTypeError::Judge(dialect.GetOperationType<FunctionDialectOperationType::DefineOperationType>()));
	ASSERT_TRUE(OperationTypeNotFunctionDefineOperationTypeError::Judge(dialect.GetOperationType<FunctionDialectOperationType::CallOperationType>()));
	ASSERT_TRUE(OperationTypeNotFunctionDefineOperationTypeError::Judge(dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>()));
	ASSERT_TRUE(OperationTypeNotFunctionDefineOperationTypeError::Judge(dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>()));
	ASSERT_TRUE(OperationTypeNotFunctionDefineOperationTypeError::Judge(control_flow_dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>()));
}

TEST(FunctionType, GetTypeNameTest)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));

	ASSERT_EQ(FunctionDialectType::FunctionType::GetTypeName(Vector<const Type*>(), Vector<const Type*>()), SGE_STR("() -> ()"));
	ASSERT_EQ(FunctionDialectType::FunctionType::GetTypeName(Vector<const Type*>({&boolean_type}), Vector<const Type*>()), SGE_STR("(Boolean) -> ()"));
	ASSERT_EQ(FunctionDialectType::FunctionType::GetTypeName(Vector<const Type*>(), Vector<const Type*>({&boolean_type})), SGE_STR("() -> (Boolean)"));
	ASSERT_EQ(FunctionDialectType::FunctionType::GetTypeName(Vector<const Type*>({&boolean_type, &other_type}), Vector<const Type*>({&boolean_type})), SGE_STR("(Boolean, TypeForTestFunctionDialect) -> (Boolean)"));
	ASSERT_EQ(FunctionDialectType::FunctionType::GetTypeName(Vector<const Type*>({&other_type}), Vector<const Type*>({&boolean_type, &other_type})), SGE_STR("(TypeForTestFunctionDialect) -> (Boolean, TypeForTestFunctionDialect)"));
}

TEST(FunctionType, GetOrAddTypeFromFunctionDefineOperationTest)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	OperationType& define_operation_type = dialect.GetOperationType<FunctionDialectOperationType::DefineOperationType>();
	OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();
	OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();

	ResultValue boolean_result(boolean_type);

	Operation define_op = OperationBuilder(define_operation_type)
							  .AddArgument<StringValue>(SGE_STR("f"))
							  .AddArgument<BlockValue>(MakeParameterOperationsForTestFunctionDialect(parameter_operation_type, {{SGE_STR("a"), &boolean_type}, {SGE_STR("b"), &other_type}}))
							  .AddArgument<ListValue>(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type)}))
							  .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result}}))
							  .Build();
	ASSERT_FALSE(dialect.HasType(SGE_STR("(Boolean, TypeForTestFunctionDialect) -> (Boolean)")));

	const FunctionDialectType::FunctionType& function_type = FunctionDialectType::FunctionType::GetOrAddTypeFromFunctionDefineOperation(dialect, define_op);
	ASSERT_EQ(function_type.GetName(), SGE_STR("(Boolean, TypeForTestFunctionDialect) -> (Boolean)"));
	ASSERT_EQ(&function_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&dialect.GetType(SGE_STR("(Boolean, TypeForTestFunctionDialect) -> (Boolean)")), &function_type);
	ASSERT_EQ(function_type.GetParameterTypes().GetSize(), 2);
	ASSERT_EQ(function_type.GetParameterTypes()[0], &boolean_type);
	ASSERT_EQ(function_type.GetParameterTypes()[1], &other_type);
	ASSERT_EQ(function_type.GetReturnTypes().GetSize(), 1);
	ASSERT_EQ(function_type.GetReturnTypes()[0], &boolean_type);

	// the existing type is reused
	ASSERT_EQ(&FunctionDialectType::FunctionType::GetOrAddTypeFromFunctionDefineOperation(dialect, define_op), &function_type);

	const FunctionDialectType::FunctionType& empty_function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>(), Vector<const Type*>());
	Operation empty_define_op = OperationBuilder(define_operation_type)
									.AddArgument<StringValue>(SGE_STR("g"))
									.AddArgument<BlockValue>(List<Operation>{})
									.AddArgument<ListValue>(Vector<const Value*>{})
									.AddArgument<BlockValue>(List<Operation>{})
									.Build();
	ASSERT_EQ(&FunctionDialectType::FunctionType::GetOrAddTypeFromFunctionDefineOperation(dialect, empty_define_op), &empty_function_type);
}

TEST(FunctionType, ConstructionTest)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();

	// FunctionType copies the given type vectors, so temporaries are fine.
	FunctionDialectType::FunctionType& function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>({&boolean_type, &other_type}), Vector<const Type*>({&boolean_type}));
	ASSERT_EQ(function_type.GetName(), SGE_STR("(Boolean, TypeForTestFunctionDialect) -> (Boolean)"));
	ASSERT_EQ(&function_type.GetBelongedDialect(), &dialect);
	ASSERT_TRUE(dialect.HasType(SGE_STR("(Boolean, TypeForTestFunctionDialect) -> (Boolean)")));
	ASSERT_EQ(&dialect.GetType(SGE_STR("(Boolean, TypeForTestFunctionDialect) -> (Boolean)")), &function_type);
	ASSERT_EQ(function_type.GetParameterTypes().GetSize(), 2);
	ASSERT_EQ(function_type.GetParameterTypes()[0], &boolean_type);
	ASSERT_EQ(function_type.GetParameterTypes()[1], &other_type);
	ASSERT_EQ(function_type.GetReturnTypes().GetSize(), 1);
	ASSERT_EQ(function_type.GetReturnTypes()[0], &boolean_type);

	FunctionDialectType::FunctionType& empty_function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>(), Vector<const Type*>());
	ASSERT_EQ(empty_function_type.GetName(), SGE_STR("() -> ()"));
	ASSERT_EQ(&empty_function_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&dialect.GetType(SGE_STR("() -> ()")), &empty_function_type);
	ASSERT_EQ(empty_function_type.GetParameterTypes().GetSize(), 0);
	ASSERT_EQ(empty_function_type.GetReturnTypes().GetSize(), 0);
}

TEST(FunctionType, DynamicCastTest)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();

	const Vector<const Type*> empty_types;
	Type& function_type = dialect.AddType<FunctionDialectType::FunctionType>(empty_types, empty_types);

	ASSERT_TRUE(FunctionDialectType::FunctionType::IsInstance(function_type));
	ASSERT_FALSE(FunctionDialectType::FunctionType::IsInstance(boolean_type));
	ASSERT_EQ(DynamicCast<FunctionDialectType::FunctionType>(function_type), &function_type);
	ASSERT_EQ(function_type.GetTypeId(), GetTypeId<FunctionDialectType::FunctionType>());
}

TEST(DefineOperationType, VerifyArgumentsTest)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();
	OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();
	const OperationType& define_operation_type = dialect.GetOperationType<FunctionDialectOperationType::DefineOperationType>();

	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);

	StringValue name(SGE_STR("f"));
	IntegerValue integer_value(1);
	BlockValue parameter_block(MakeParameterOperationsForTestFunctionDialect(parameter_operation_type, {{SGE_STR("a"), &boolean_type}, {SGE_STR("b"), &other_type}}));
	BlockValue empty_block(List<Operation>{});
	ListValue boolean_return_types(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type)}));
	ListValue other_return_types(Vector<const Value*>({DefaultAllocator::New<TypeValue>(other_type)}));
	ListValue empty_return_types(Vector<const Value*>{});
	ListValue invalid_return_types(Vector<const Value*>({DefaultAllocator::New<IntegerValue>(1)}));
	BlockValue boolean_body(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result}}));
	BlockValue empty_return_body(MakeReturnOperationsForTestFunctionDialect(return_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})));
	BlockValue mismatched_return_body(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result}, {&other_result}}));

	ASSERT_TRUE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &boolean_return_types, &boolean_body})));
	ASSERT_TRUE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &empty_block, &empty_return_types, &empty_block})));
	ASSERT_TRUE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &empty_return_types, &empty_return_body})));

	// argument size
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &boolean_return_types})));
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &boolean_return_types, &boolean_body, &boolean_body})));

	// name
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&integer_value, &parameter_block, &boolean_return_types, &boolean_body})));

	// parameter block
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &integer_value, &boolean_return_types, &boolean_body})));

	// return types
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &integer_value, &boolean_body})));
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &invalid_return_types, &boolean_body})));

	// body block
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &boolean_return_types, &integer_value})));
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &boolean_return_types, &mismatched_return_body})));

	// the given return types should match the types returned by the body block
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &other_return_types, &boolean_body})));
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &empty_return_types, &boolean_body})));
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &boolean_return_types, &empty_block})));
	ASSERT_FALSE(define_operation_type.VerifyArguments(Vector<const Value*>({&name, &parameter_block, &boolean_return_types, &empty_return_body})));
}

TEST(DefineOperationType, VerifyResultsTest)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();
	OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();
	const OperationType& define_operation_type = dialect.GetOperationType<FunctionDialectOperationType::DefineOperationType>();

	const Type& function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>({&boolean_type, &other_type}), Vector<const Type*>({&boolean_type}));
	const Type& other_function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>({&boolean_type, &other_type}), Vector<const Type*>({&other_type}));
	const Type& empty_function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>(), Vector<const Type*>());

	ResultValue boolean_result(boolean_type);
	ResultValue function_result1(function_type);
	ResultValue function_result2(function_type);
	ResultValue other_function_result(other_function_type);
	ResultValue empty_function_result(empty_function_type);

	StringValue name(SGE_STR("f"));
	BlockValue parameter_block(MakeParameterOperationsForTestFunctionDialect(parameter_operation_type, {{SGE_STR("a"), &boolean_type}, {SGE_STR("b"), &other_type}}));
	BlockValue empty_block(List<Operation>{});
	ListValue boolean_return_types(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type)}));
	ListValue empty_return_types(Vector<const Value*>{});
	BlockValue boolean_body(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result}}));

	const Vector<const Value*> arguments({&name, &parameter_block, &boolean_return_types, &boolean_body});
	ASSERT_TRUE(define_operation_type.VerifyResults(Vector<const ResultValue*>({&function_result1}), arguments));
	ASSERT_FALSE(define_operation_type.VerifyResults(Vector<const ResultValue*>(), arguments));
	ASSERT_FALSE(define_operation_type.VerifyResults(Vector<const ResultValue*>({&other_function_result}), arguments));
	ASSERT_FALSE(define_operation_type.VerifyResults(Vector<const ResultValue*>({&empty_function_result}), arguments));
	ASSERT_FALSE(define_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result}), arguments));
	ASSERT_FALSE(define_operation_type.VerifyResults(Vector<const ResultValue*>({&function_result1, &function_result2}), arguments));

	const Vector<const Value*> empty_arguments({&name, &empty_block, &empty_return_types, &empty_block});
	ASSERT_TRUE(define_operation_type.VerifyResults(Vector<const ResultValue*>({&empty_function_result}), empty_arguments));
	ASSERT_FALSE(define_operation_type.VerifyResults(Vector<const ResultValue*>({&function_result1}), empty_arguments));
}

TEST(DefineOperationType, InferReturnTypesTest)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();
	OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();
	const InferReturnTypeOperationTypeInterface& infer_interface = dialect.GetOperationType<FunctionDialectOperationType::DefineOperationType>().GetInterface<InferReturnTypeOperationTypeInterface>();

	// the function type needs to be defined manually before inferring
	const Type& function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>({&boolean_type, &other_type}), Vector<const Type*>({&boolean_type}));
	const Type& empty_function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>(), Vector<const Type*>());

	ResultValue boolean_result(boolean_type);

	StringValue name(SGE_STR("f"));
	BlockValue parameter_block(MakeParameterOperationsForTestFunctionDialect(parameter_operation_type, {{SGE_STR("a"), &boolean_type}, {SGE_STR("b"), &other_type}}));
	BlockValue empty_block(List<Operation>{});
	ListValue boolean_return_types(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type)}));
	ListValue empty_return_types(Vector<const Value*>{});
	BlockValue boolean_body(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result}}));

	auto result = infer_interface.InferReturnTypes(Vector<const Value*>({&name, &parameter_block, &boolean_return_types, &boolean_body}));
	ASSERT_TRUE(result.HasValue());
	ASSERT_EQ(result.Get().GetSize(), 1);
	ASSERT_EQ(result.Get()[0], &function_type);

	auto empty_result = infer_interface.InferReturnTypes(Vector<const Value*>({&name, &empty_block, &empty_return_types, &empty_block}));
	ASSERT_TRUE(empty_result.HasValue());
	ASSERT_EQ(empty_result.Get().GetSize(), 1);
	ASSERT_EQ(empty_result.Get()[0], &empty_function_type);
}

TEST(DefineOperationType, BuildOperationTest)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	OperationType& define_operation_type = dialect.GetOperationType<FunctionDialectOperationType::DefineOperationType>();
	OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();
	OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();

	const Type& function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>({&boolean_type}), Vector<const Type*>({&boolean_type}));
	const Type& other_function_type = dialect.AddType<FunctionDialectType::FunctionType>(Vector<const Type*>({&boolean_type}), Vector<const Type*>({&other_type}));

	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);

	Operation define_op = OperationBuilder(define_operation_type)
							  .AddArgument<StringValue>(SGE_STR("f"))
							  .AddArgument<BlockValue>(MakeParameterOperationsForTestFunctionDialect(parameter_operation_type, {{SGE_STR("a"), &boolean_type}}))
							  .AddArgument<ListValue>(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type)}))
							  .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result}}))
							  .InferReturnValues()
							  .Build();
	ASSERT_EQ(&define_op.GetOperationType(), &define_operation_type);
	ASSERT_EQ(define_op.GetArguments().GetSize(), 4);
	ASSERT_EQ(define_op.GetResults().GetSize(), 1);
	ASSERT_EQ(&define_op.GetResults()[0]->GetType(), &function_type);
	ASSERT_EQ(define_op.GetResults()[0]->GetBelongedOperation(), &define_op);
	ASSERT_TRUE(define_op.Verify());

	Operation wrong_result_op = OperationBuilder(define_operation_type)
									.AddArgument<StringValue>(SGE_STR("f"))
									.AddArgument<BlockValue>(MakeParameterOperationsForTestFunctionDialect(parameter_operation_type, {{SGE_STR("a"), &boolean_type}}))
									.AddArgument<ListValue>(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type)}))
									.AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result}}))
									.AddResult(other_function_type)
									.Build();
	ASSERT_FALSE(wrong_result_op.Verify());

	Operation no_result_op = OperationBuilder(define_operation_type)
								 .AddArgument<StringValue>(SGE_STR("f"))
								 .AddArgument<BlockValue>(MakeParameterOperationsForTestFunctionDialect(parameter_operation_type, {{SGE_STR("a"), &boolean_type}}))
								 .AddArgument<ListValue>(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type)}))
								 .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result}}))
								 .Build();
	ASSERT_FALSE(no_result_op.Verify());

	// the body block returns another type, so the arguments are invalid and the result is not inferred
	Operation mismatched_body_op = OperationBuilder(define_operation_type)
									   .AddArgument<StringValue>(SGE_STR("f"))
									   .AddArgument<BlockValue>(MakeParameterOperationsForTestFunctionDialect(parameter_operation_type, {{SGE_STR("a"), &boolean_type}}))
									   .AddArgument<ListValue>(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type)}))
									   .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&other_result}}))
									   .InferReturnValues()
									   .Build();
	ASSERT_EQ(mismatched_body_op.GetResults().GetSize(), 0);
	ASSERT_FALSE(mismatched_body_op.Verify());
}

TEST(CallOperationType, VerifyArgumentsTest)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	const OperationType& call_operation_type = dialect.GetOperationType<FunctionDialectOperationType::CallOperationType>();

	const Vector<const Type*> parameter_types({&boolean_type, &other_type});
	const Vector<const Type*> return_types({&boolean_type});
	const Vector<const Type*> empty_types;
	const Type& function_type = dialect.AddType<FunctionDialectType::FunctionType>(parameter_types, return_types);
	const Type& empty_function_type = dialect.AddType<FunctionDialectType::FunctionType>(empty_types, empty_types);

	ResultValue function_result(function_type);
	ResultValue empty_function_result(empty_function_type);
	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);
	ReferenceValue function_reference(function_result);
	ReferenceValue empty_function_reference(empty_function_result);
	ReferenceValue non_function_reference(boolean_result);
	IntegerValue integer_value(1);

	ListValue arguments(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(boolean_result), DefaultAllocator::New<ReferenceValue>(other_result)}));
	ListValue reversed_arguments(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(other_result), DefaultAllocator::New<ReferenceValue>(boolean_result)}));
	ListValue too_few_arguments(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(boolean_result)}));
	ListValue literal_arguments(Vector<const Value*>({DefaultAllocator::New<BooleanValue>(true), DefaultAllocator::New<ReferenceValue>(other_result)}));
	ListValue empty_arguments(Vector<const Value*>{});

	ASSERT_TRUE(call_operation_type.VerifyArguments(Vector<const Value*>({&function_reference, &arguments})));
	ASSERT_TRUE(call_operation_type.VerifyArguments(Vector<const Value*>({&empty_function_reference, &empty_arguments})));

	// argument size
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&function_reference})));
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&function_reference, &arguments, &arguments})));

	// function
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&non_function_reference, &arguments})));
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&function_result, &arguments})));
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&integer_value, &arguments})));

	// argument list
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&function_reference, &integer_value})));
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&function_reference, &reversed_arguments})));
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&function_reference, &too_few_arguments})));
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&function_reference, &empty_arguments})));
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&function_reference, &literal_arguments})));
	ASSERT_FALSE(call_operation_type.VerifyArguments(Vector<const Value*>({&empty_function_reference, &arguments})));
}

TEST(CallOperationType, VerifyResultsTest)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	const OperationType& call_operation_type = dialect.GetOperationType<FunctionDialectOperationType::CallOperationType>();

	const Vector<const Type*> parameter_types({&boolean_type});
	const Vector<const Type*> return_types({&boolean_type, &other_type});
	const Vector<const Type*> empty_types;
	const Type& function_type = dialect.AddType<FunctionDialectType::FunctionType>(parameter_types, return_types);
	const Type& empty_function_type = dialect.AddType<FunctionDialectType::FunctionType>(empty_types, empty_types);

	ResultValue function_result(function_type);
	ResultValue empty_function_result(empty_function_type);
	ResultValue argument_result(boolean_type);
	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);
	ReferenceValue function_reference(function_result);
	ReferenceValue empty_function_reference(empty_function_result);
	ListValue arguments(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(argument_result)}));
	ListValue empty_arguments(Vector<const Value*>{});

	const Vector<const Value*> call_arguments({&function_reference, &arguments});
	ASSERT_TRUE(call_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result, &other_result}), call_arguments));
	ASSERT_FALSE(call_operation_type.VerifyResults(Vector<const ResultValue*>({&other_result, &boolean_result}), call_arguments));
	ASSERT_FALSE(call_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result}), call_arguments));
	ASSERT_FALSE(call_operation_type.VerifyResults(Vector<const ResultValue*>(), call_arguments));

	const Vector<const Value*> empty_call_arguments({&empty_function_reference, &empty_arguments});
	ASSERT_TRUE(call_operation_type.VerifyResults(Vector<const ResultValue*>(), empty_call_arguments));
	ASSERT_FALSE(call_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result}), empty_call_arguments));
}

TEST(CallOperationType, InferReturnTypesTest)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	const InferReturnTypeOperationTypeInterface& infer_interface = dialect.GetOperationType<FunctionDialectOperationType::CallOperationType>().GetInterface<InferReturnTypeOperationTypeInterface>();

	const Vector<const Type*> parameter_types({&boolean_type});
	const Vector<const Type*> return_types({&boolean_type, &other_type});
	const Vector<const Type*> empty_types;
	const Type& function_type = dialect.AddType<FunctionDialectType::FunctionType>(parameter_types, return_types);
	const Type& empty_function_type = dialect.AddType<FunctionDialectType::FunctionType>(empty_types, empty_types);

	ResultValue function_result(function_type);
	ResultValue empty_function_result(empty_function_type);
	ResultValue argument_result(boolean_type);
	ReferenceValue function_reference(function_result);
	ReferenceValue empty_function_reference(empty_function_result);
	ListValue arguments(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(argument_result)}));
	ListValue empty_arguments(Vector<const Value*>{});

	auto result = infer_interface.InferReturnTypes(Vector<const Value*>({&function_reference, &arguments}));
	ASSERT_TRUE(result.HasValue());
	ASSERT_EQ(result.Get().GetSize(), 2);
	ASSERT_EQ(result.Get()[0], &boolean_type);
	ASSERT_EQ(result.Get()[1], &other_type);

	auto empty_result = infer_interface.InferReturnTypes(Vector<const Value*>({&empty_function_reference, &empty_arguments}));
	ASSERT_TRUE(empty_result.HasValue());
	ASSERT_EQ(empty_result.Get().GetSize(), 0);
}

TEST(CallOperationType, BuildOperationTest)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	OperationType& call_operation_type = dialect.GetOperationType<FunctionDialectOperationType::CallOperationType>();

	const Vector<const Type*> parameter_types({&boolean_type, &other_type});
	const Vector<const Type*> return_types({&boolean_type});
	const Vector<const Type*> empty_types;
	const Type& function_type = dialect.AddType<FunctionDialectType::FunctionType>(parameter_types, return_types);
	const Type& empty_function_type = dialect.AddType<FunctionDialectType::FunctionType>(empty_types, empty_types);

	ResultValue function_result(function_type);
	ResultValue empty_function_result(empty_function_type);
	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);

	Operation call_op = OperationBuilder(call_operation_type)
							.AddArgument<ReferenceValue>(function_result)
							.AddArgument<ListValue>(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(boolean_result), DefaultAllocator::New<ReferenceValue>(other_result)}))
							.InferReturnValues()
							.Build();
	ASSERT_EQ(&call_op.GetOperationType(), &call_operation_type);
	ASSERT_EQ(call_op.GetArguments().GetSize(), 2);
	ASSERT_EQ(call_op.GetResults().GetSize(), 1);
	ASSERT_EQ(&call_op.GetResults()[0]->GetType(), &boolean_type);
	ASSERT_EQ(call_op.GetResults()[0]->GetBelongedOperation(), &call_op);
	ASSERT_TRUE(call_op.Verify());

	Operation empty_call_op = OperationBuilder(call_operation_type)
								  .AddArgument<ReferenceValue>(empty_function_result)
								  .AddArgument<ListValue>(Vector<const Value*>{})
								  .InferReturnValues()
								  .Build();
	ASSERT_EQ(empty_call_op.GetArguments().GetSize(), 2);
	ASSERT_EQ(empty_call_op.GetResults().GetSize(), 0);
	ASSERT_TRUE(empty_call_op.Verify());

	Operation wrong_argument_op = OperationBuilder(call_operation_type)
									  .AddArgument<ReferenceValue>(function_result)
									  .AddArgument<ListValue>(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(other_result), DefaultAllocator::New<ReferenceValue>(boolean_result)}))
									  .InferReturnValues()
									  .Build();
	ASSERT_EQ(wrong_argument_op.GetResults().GetSize(), 0);
	ASSERT_FALSE(wrong_argument_op.Verify());

	Operation wrong_result_op = OperationBuilder(call_operation_type)
									.AddArgument<ReferenceValue>(function_result)
									.AddArgument<ListValue>(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(boolean_result), DefaultAllocator::New<ReferenceValue>(other_result)}))
									.AddResult(other_type)
									.Build();
	ASSERT_FALSE(wrong_result_op.Verify());

	Operation no_result_op = OperationBuilder(call_operation_type)
								 .AddArgument<ReferenceValue>(function_result)
								 .AddArgument<ListValue>(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(boolean_result), DefaultAllocator::New<ReferenceValue>(other_result)}))
								 .Build();
	ASSERT_FALSE(no_result_op.Verify());
}

TEST(ParameterOperationType, VerifyArgumentsTest)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	const OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();

	ResultValue boolean_result(boolean_type);
	ReferenceValue reference(boolean_result);
	StringValue name(SGE_STR("a"));
	TypeValue type_value(boolean_type);
	IntegerValue integer_value(1);

	ASSERT_TRUE(parameter_operation_type.VerifyArguments(Vector<const Value*>({&name, &type_value})));

	// argument size
	ASSERT_FALSE(parameter_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_FALSE(parameter_operation_type.VerifyArguments(Vector<const Value*>({&name})));
	ASSERT_FALSE(parameter_operation_type.VerifyArguments(Vector<const Value*>({&name, &type_value, &type_value})));

	// name
	ASSERT_FALSE(parameter_operation_type.VerifyArguments(Vector<const Value*>({&integer_value, &type_value})));
	ASSERT_FALSE(parameter_operation_type.VerifyArguments(Vector<const Value*>({&type_value, &type_value})));

	// type
	ASSERT_FALSE(parameter_operation_type.VerifyArguments(Vector<const Value*>({&name, &integer_value})));
	ASSERT_FALSE(parameter_operation_type.VerifyArguments(Vector<const Value*>({&name, &name})));
	ASSERT_FALSE(parameter_operation_type.VerifyArguments(Vector<const Value*>({&name, &reference})));
}

TEST(ParameterOperationType, VerifyResultsTest)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	const OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();

	ResultValue boolean_result1(boolean_type);
	ResultValue boolean_result2(boolean_type);
	ResultValue other_result(other_type);
	StringValue name(SGE_STR("a"));
	TypeValue boolean_type_value(boolean_type);
	TypeValue other_type_value(other_type);

	const Vector<const Value*> boolean_arguments({&name, &boolean_type_value});
	ASSERT_TRUE(parameter_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), boolean_arguments));
	ASSERT_FALSE(parameter_operation_type.VerifyResults(Vector<const ResultValue*>(), boolean_arguments));
	ASSERT_FALSE(parameter_operation_type.VerifyResults(Vector<const ResultValue*>({&other_result}), boolean_arguments));
	ASSERT_FALSE(parameter_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1, &boolean_result2}), boolean_arguments));

	const Vector<const Value*> other_arguments({&name, &other_type_value});
	ASSERT_TRUE(parameter_operation_type.VerifyResults(Vector<const ResultValue*>({&other_result}), other_arguments));
	ASSERT_FALSE(parameter_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), other_arguments));
}

TEST(ParameterOperationType, InferReturnTypesTest)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	const InferReturnTypeOperationTypeInterface& infer_interface = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>().GetInterface<InferReturnTypeOperationTypeInterface>();

	StringValue name(SGE_STR("a"));
	TypeValue boolean_type_value(boolean_type);
	TypeValue other_type_value(other_type);

	auto boolean_result = infer_interface.InferReturnTypes(Vector<const Value*>({&name, &boolean_type_value}));
	ASSERT_TRUE(boolean_result.HasValue());
	ASSERT_EQ(boolean_result.Get().GetSize(), 1);
	ASSERT_EQ(boolean_result.Get()[0], &boolean_type);

	auto other_result = infer_interface.InferReturnTypes(Vector<const Value*>({&name, &other_type_value}));
	ASSERT_TRUE(other_result.HasValue());
	ASSERT_EQ(other_result.Get().GetSize(), 1);
	ASSERT_EQ(other_result.Get()[0], &other_type);
}

TEST(ParameterOperationType, BuildOperationTest)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();

	Operation parameter_op = BuildParameterOperationForTestFunctionDialect(parameter_operation_type, SGE_STR("a"), boolean_type);
	ASSERT_EQ(&parameter_op.GetOperationType(), &parameter_operation_type);
	ASSERT_EQ(parameter_op.GetArguments().GetSize(), 2);
	ASSERT_EQ(DynamicCast<const StringValue>(*parameter_op.GetArguments()[0])->GetValue(), SGE_STR("a"));
	ASSERT_EQ(&DynamicCast<const TypeValue>(*parameter_op.GetArguments()[1])->GetType(), &boolean_type);
	ASSERT_EQ(parameter_op.GetResults().GetSize(), 1);
	ASSERT_EQ(&parameter_op.GetResults()[0]->GetType(), &boolean_type);
	ASSERT_EQ(parameter_op.GetResults()[0]->GetBelongedOperation(), &parameter_op);
	ASSERT_TRUE(parameter_op.Verify());

	Operation wrong_result_op = OperationBuilder(parameter_operation_type)
									.AddArgument<StringValue>(SGE_STR("a"))
									.AddArgument<TypeValue>(boolean_type)
									.AddResult(other_type)
									.Build();
	ASSERT_FALSE(wrong_result_op.Verify());

	Operation no_result_op = OperationBuilder(parameter_operation_type)
								 .AddArgument<StringValue>(SGE_STR("a"))
								 .AddArgument<TypeValue>(boolean_type)
								 .Build();
	ASSERT_FALSE(no_result_op.Verify());

	Operation wrong_name_op = OperationBuilder(parameter_operation_type)
								  .AddArgument<IntegerValue>(1)
								  .AddArgument<TypeValue>(boolean_type)
								  .AddResult(boolean_type)
								  .Build();
	ASSERT_FALSE(wrong_name_op.Verify());
}

TEST(ReturnOperationType, VerifyArgumentsTest)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	const OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();

	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);
	ReferenceValue boolean_reference(boolean_result);
	ReferenceValue other_reference(other_result);
	BooleanValue literal_value(true);

	ASSERT_TRUE(return_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_TRUE(return_operation_type.VerifyArguments(Vector<const Value*>({&boolean_reference})));
	ASSERT_TRUE(return_operation_type.VerifyArguments(Vector<const Value*>({&boolean_reference, &other_reference})));

	ASSERT_FALSE(return_operation_type.VerifyArguments(Vector<const Value*>({&literal_value})));
	ASSERT_FALSE(return_operation_type.VerifyArguments(Vector<const Value*>({&boolean_result})));
	ASSERT_FALSE(return_operation_type.VerifyArguments(Vector<const Value*>({&boolean_reference, &literal_value})));
}

TEST(ReturnOperationType, BuildOperationTest)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();

	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);

	Operation return_op = BuildReturnOperationForTestFunctionDialect(return_operation_type, {&boolean_result, &other_result});
	ASSERT_EQ(&return_op.GetOperationType(), &return_operation_type);
	ASSERT_EQ(return_op.GetArguments().GetSize(), 2);
	ASSERT_EQ(&DynamicCast<const ReferenceValue>(*return_op.GetArguments()[0])->GetResultValue(), &boolean_result);
	ASSERT_EQ(&DynamicCast<const ReferenceValue>(*return_op.GetArguments()[1])->GetResultValue(), &other_result);
	ASSERT_EQ(return_op.GetResults().GetSize(), 0);
	ASSERT_TRUE(return_op.Verify());

	Operation empty_return_op = BuildReturnOperationForTestFunctionDialect(return_operation_type, Vector<ResultValue*>());
	ASSERT_EQ(empty_return_op.GetArguments().GetSize(), 0);
	ASSERT_EQ(empty_return_op.GetResults().GetSize(), 0);
	ASSERT_TRUE(empty_return_op.Verify());

	Operation literal_return_op = OperationBuilder(return_operation_type).AddArgument<BooleanValue>(true).Build();
	ASSERT_FALSE(literal_return_op.Verify());
}

TEST(GetParameterTypesFromBlock, Test)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();
	OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();

	BlockValue empty_block(List<Operation>{});
	ASSERT_EQ(FunctionDialectOperationType::Detail::GetParameterTypesFromBlock(empty_block).GetSize(), 0);

	BlockValue no_parameter_block(MakeReturnOperationsForTestFunctionDialect(return_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})));
	ASSERT_EQ(FunctionDialectOperationType::Detail::GetParameterTypesFromBlock(no_parameter_block).GetSize(), 0);

	// non-parameter operations are ignored
	List<Operation> operations;
	operations.EmplaceBack(BuildParameterOperationForTestFunctionDialect(parameter_operation_type, SGE_STR("a"), boolean_type));
	operations.EmplaceBack(BuildParameterOperationForTestFunctionDialect(parameter_operation_type, SGE_STR("b"), other_type));
	operations.EmplaceBack(BuildReturnOperationForTestFunctionDialect(return_operation_type, Vector<ResultValue*>()));
	operations.EmplaceBack(BuildParameterOperationForTestFunctionDialect(parameter_operation_type, SGE_STR("c"), boolean_type));
	BlockValue parameter_block(std::move(operations));

	auto parameter_types = FunctionDialectOperationType::Detail::GetParameterTypesFromBlock(parameter_block);
	ASSERT_EQ(parameter_types.GetSize(), 3);
	ASSERT_EQ(parameter_types[0], &boolean_type);
	ASSERT_EQ(parameter_types[1], &other_type);
	ASSERT_EQ(parameter_types[2], &boolean_type);
}

TEST(GetReturnValueTypesFromList, Test)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));

	ListValue empty_list(Vector<const Value*>{});
	auto empty_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromList(empty_list);
	ASSERT_TRUE(empty_result.HasValue());
	ASSERT_EQ(empty_result.Get().GetSize(), 0);

	ListValue type_list(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type), DefaultAllocator::New<TypeValue>(other_type)}));
	auto type_list_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromList(type_list);
	ASSERT_TRUE(type_list_result.HasValue());
	ASSERT_EQ(type_list_result.Get().GetSize(), 2);
	ASSERT_EQ(type_list_result.Get()[0], &boolean_type);
	ASSERT_EQ(type_list_result.Get()[1], &other_type);

	ListValue invalid_list(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type), DefaultAllocator::New<IntegerValue>(1)}));
	ASSERT_FALSE(FunctionDialectOperationType::Detail::GetReturnValueTypesFromList(invalid_list).HasValue());
}

TEST(GetReturnValueTypesFromBlock, Test)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));
	FunctionDialect& dialect = context.AddDialect<FunctionDialect>();
	ControlFlowDialect& control_flow_dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& parameter_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ParameterOperationType>();
	OperationType& return_operation_type = dialect.GetOperationType<FunctionDialectOperationType::ReturnOperationType>();
	OperationType& if_operation_type = control_flow_dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>();
	OperationType& while_operation_type = control_flow_dialect.GetOperationType<ControlFlowDialectOperationType::WhileOperationType>();

	ResultValue condition_result(boolean_type);
	ResultValue boolean_result1(boolean_type);
	ResultValue boolean_result2(boolean_type);
	ResultValue other_result(other_type);

	BlockValue empty_block(List<Operation>{});
	auto empty_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(empty_block);
	ASSERT_TRUE(empty_block_result.HasValue());
	ASSERT_EQ(empty_block_result.Get().m_First.GetSize(), 0);
	ASSERT_FALSE(empty_block_result.Get().m_Second);

	BlockValue empty_return_block(MakeReturnOperationsForTestFunctionDialect(return_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})));
	auto empty_return_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(empty_return_block);
	ASSERT_TRUE(empty_return_block_result.HasValue());
	ASSERT_EQ(empty_return_block_result.Get().m_First.GetSize(), 0);
	ASSERT_TRUE(empty_return_block_result.Get().m_Second);

	BlockValue single_return_block(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result1, &other_result}}));
	auto single_return_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(single_return_block);
	ASSERT_TRUE(single_return_block_result.HasValue());
	ASSERT_EQ(single_return_block_result.Get().m_First.GetSize(), 2);
	ASSERT_EQ(single_return_block_result.Get().m_First[0], &boolean_type);
	ASSERT_EQ(single_return_block_result.Get().m_First[1], &other_type);
	ASSERT_TRUE(single_return_block_result.Get().m_Second);

	BlockValue same_type_multiple_return_block(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result1}, {&boolean_result2}}));
	auto same_type_multiple_return_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(same_type_multiple_return_block);
	ASSERT_TRUE(same_type_multiple_return_block_result.HasValue());
	ASSERT_EQ(same_type_multiple_return_block_result.Get().m_First.GetSize(), 1);
	ASSERT_EQ(same_type_multiple_return_block_result.Get().m_First[0], &boolean_type);
	ASSERT_TRUE(same_type_multiple_return_block_result.Get().m_Second);

	BlockValue different_type_multiple_return_block(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result1}, {&other_result}}));
	ASSERT_FALSE(FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(different_type_multiple_return_block).HasValue());

	// non-return operations without runnable blocks are ignored
	List<Operation> parameter_and_return_operations;
	parameter_and_return_operations.EmplaceBack(BuildParameterOperationForTestFunctionDialect(parameter_operation_type, SGE_STR("a"), boolean_type));
	parameter_and_return_operations.EmplaceBack(BuildReturnOperationForTestFunctionDialect(return_operation_type, {&boolean_result1}));
	BlockValue parameter_and_return_block(std::move(parameter_and_return_operations));
	auto parameter_and_return_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(parameter_and_return_block);
	ASSERT_TRUE(parameter_and_return_block_result.HasValue());
	ASSERT_EQ(parameter_and_return_block_result.Get().m_First.GetSize(), 1);
	ASSERT_EQ(parameter_and_return_block_result.Get().m_First[0], &boolean_type);
	ASSERT_TRUE(parameter_and_return_block_result.Get().m_Second);

	// return in the then block of the nested if operation
	List<Operation> nested_then_operations;
	nested_then_operations.EmplaceBack(OperationBuilder(if_operation_type)
										   .AddArgument<ReferenceValue>(condition_result)
										   .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result1}}))
										   .Build());
	nested_then_operations.EmplaceBack(BuildReturnOperationForTestFunctionDialect(return_operation_type, {&boolean_result2}));
	BlockValue nested_then_block(std::move(nested_then_operations));
	auto nested_then_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_then_block);
	ASSERT_TRUE(nested_then_block_result.HasValue());
	ASSERT_EQ(nested_then_block_result.Get().m_First.GetSize(), 1);
	ASSERT_EQ(nested_then_block_result.Get().m_First[0], &boolean_type);
	ASSERT_TRUE(nested_then_block_result.Get().m_Second);

	// return in both the then block and the else block of the nested if operation
	List<Operation> nested_if_else_operations;
	nested_if_else_operations.EmplaceBack(OperationBuilder(if_operation_type)
											  .AddArgument<ReferenceValue>(condition_result)
											  .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result1, &other_result}}))
											  .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result2, &other_result}}))
											  .Build());
	BlockValue nested_if_else_block(std::move(nested_if_else_operations));
	auto nested_if_else_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_if_else_block);
	ASSERT_TRUE(nested_if_else_block_result.HasValue());
	ASSERT_EQ(nested_if_else_block_result.Get().m_First.GetSize(), 2);
	ASSERT_EQ(nested_if_else_block_result.Get().m_First[0], &boolean_type);
	ASSERT_EQ(nested_if_else_block_result.Get().m_First[1], &other_type);
	ASSERT_TRUE(nested_if_else_block_result.Get().m_Second);

	// return in the body block of the nested while operation
	List<Operation> nested_while_operations;
	nested_while_operations.EmplaceBack(OperationBuilder(while_operation_type)
											.AddArgument<ReferenceValue>(condition_result)
											.AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&other_result}}))
											.Build());
	BlockValue nested_while_block(std::move(nested_while_operations));
	auto nested_while_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_while_block);
	ASSERT_TRUE(nested_while_block_result.HasValue());
	ASSERT_EQ(nested_while_block_result.Get().m_First.GetSize(), 1);
	ASSERT_EQ(nested_while_block_result.Get().m_First[0], &other_type);
	ASSERT_TRUE(nested_while_block_result.Get().m_Second);

	// the nested block without return operation does not affect the return types
	List<Operation> nested_no_return_operations;
	nested_no_return_operations.EmplaceBack(OperationBuilder(if_operation_type)
												.AddArgument<ReferenceValue>(condition_result)
												.AddArgument<BlockValue>(List<Operation>{})
												.Build());
	BlockValue nested_no_return_block(std::move(nested_no_return_operations));
	auto nested_no_return_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_no_return_block);
	ASSERT_TRUE(nested_no_return_block_result.HasValue());
	ASSERT_EQ(nested_no_return_block_result.Get().m_First.GetSize(), 0);
	ASSERT_FALSE(nested_no_return_block_result.Get().m_Second);

	List<Operation> nested_no_return_then_return_operations;
	nested_no_return_then_return_operations.EmplaceBack(OperationBuilder(if_operation_type)
															.AddArgument<ReferenceValue>(condition_result)
															.AddArgument<BlockValue>(List<Operation>{})
															.Build());
	nested_no_return_then_return_operations.EmplaceBack(BuildReturnOperationForTestFunctionDialect(return_operation_type, {&boolean_result1}));
	BlockValue nested_no_return_then_return_block(std::move(nested_no_return_then_return_operations));
	auto nested_no_return_then_return_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_no_return_then_return_block);
	ASSERT_TRUE(nested_no_return_then_return_block_result.HasValue());
	ASSERT_EQ(nested_no_return_then_return_block_result.Get().m_First.GetSize(), 1);
	ASSERT_EQ(nested_no_return_then_return_block_result.Get().m_First[0], &boolean_type);
	ASSERT_TRUE(nested_no_return_then_return_block_result.Get().m_Second);

	// only one branch of the nested if operation has return operation
	List<Operation> nested_one_branch_return_operations;
	nested_one_branch_return_operations.EmplaceBack(OperationBuilder(if_operation_type)
														.AddArgument<ReferenceValue>(condition_result)
														.AddArgument<BlockValue>(List<Operation>{})
														.AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&other_result}}))
														.Build());
	BlockValue nested_one_branch_return_block(std::move(nested_one_branch_return_operations));
	auto nested_one_branch_return_block_result = FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_one_branch_return_block);
	ASSERT_TRUE(nested_one_branch_return_block_result.HasValue());
	ASSERT_EQ(nested_one_branch_return_block_result.Get().m_First.GetSize(), 1);
	ASSERT_EQ(nested_one_branch_return_block_result.Get().m_First[0], &other_type);
	ASSERT_TRUE(nested_one_branch_return_block_result.Get().m_Second);

	// the empty return operation in the nested block is different from the return operation with values
	List<Operation> nested_empty_return_operations;
	nested_empty_return_operations.EmplaceBack(OperationBuilder(if_operation_type)
												   .AddArgument<ReferenceValue>(condition_result)
												   .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})))
												   .Build());
	nested_empty_return_operations.EmplaceBack(BuildReturnOperationForTestFunctionDialect(return_operation_type, {&boolean_result1}));
	BlockValue nested_empty_return_block(std::move(nested_empty_return_operations));
	ASSERT_FALSE(FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_empty_return_block).HasValue());

	// the return types of the nested block are different from the outer block
	List<Operation> nested_mismatched_operations;
	nested_mismatched_operations.EmplaceBack(OperationBuilder(if_operation_type)
												 .AddArgument<ReferenceValue>(condition_result)
												 .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&other_result}}))
												 .Build());
	nested_mismatched_operations.EmplaceBack(BuildReturnOperationForTestFunctionDialect(return_operation_type, {&boolean_result1}));
	BlockValue nested_mismatched_block(std::move(nested_mismatched_operations));
	ASSERT_FALSE(FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_mismatched_block).HasValue());

	// the then block and the else block of the nested if operation return different types
	List<Operation> nested_mismatched_if_else_operations;
	nested_mismatched_if_else_operations.EmplaceBack(OperationBuilder(if_operation_type)
														 .AddArgument<ReferenceValue>(condition_result)
														 .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result1}}))
														 .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&other_result}}))
														 .Build());
	BlockValue nested_mismatched_if_else_block(std::move(nested_mismatched_if_else_operations));
	ASSERT_FALSE(FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_mismatched_if_else_block).HasValue());

	// the invalid nested block makes the outer block invalid
	List<Operation> nested_invalid_operations;
	nested_invalid_operations.EmplaceBack(OperationBuilder(if_operation_type)
											  .AddArgument<ReferenceValue>(condition_result)
											  .AddArgument<BlockValue>(MakeReturnOperationsForTestFunctionDialect(return_operation_type, {{&boolean_result1}, {&other_result}}))
											  .Build());
	BlockValue nested_invalid_block(std::move(nested_invalid_operations));
	ASSERT_FALSE(FunctionDialectOperationType::Detail::GetReturnValueTypesFromBlock(nested_invalid_block).HasValue());
}

TEST(GetArgumentTypesFromList, Test)
{
	Context context;
	Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));

	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);

	ListValue empty_list(Vector<const Value*>{});
	auto empty_result = FunctionDialectOperationType::Detail::GetArgumentTypesFromList(empty_list);
	ASSERT_TRUE(empty_result.HasValue());
	ASSERT_EQ(empty_result.Get().GetSize(), 0);

	ListValue reference_list(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(other_result), DefaultAllocator::New<ReferenceValue>(boolean_result)}));
	auto reference_list_result = FunctionDialectOperationType::Detail::GetArgumentTypesFromList(reference_list);
	ASSERT_TRUE(reference_list_result.HasValue());
	ASSERT_EQ(reference_list_result.Get().GetSize(), 2);
	ASSERT_EQ(reference_list_result.Get()[0], &other_type);
	ASSERT_EQ(reference_list_result.Get()[1], &boolean_type);

	ListValue literal_list(Vector<const Value*>({DefaultAllocator::New<ReferenceValue>(boolean_result), DefaultAllocator::New<BooleanValue>(true)}));
	ASSERT_FALSE(FunctionDialectOperationType::Detail::GetArgumentTypesFromList(literal_list).HasValue());

	ListValue type_list(Vector<const Value*>({DefaultAllocator::New<TypeValue>(boolean_type)}));
	ASSERT_FALSE(FunctionDialectOperationType::Detail::GetArgumentTypesFromList(type_list).HasValue());
}

TEST(GetTypesFromResult, Test)
{
	Context context;
	const Type& boolean_type = context.AddDialect<BaseDialect>().GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestFunctionDialect>().GetType(SGE_STR("TypeForTestFunctionDialect"));

	ResultValue boolean_result1(boolean_type);
	ResultValue boolean_result2(boolean_type);
	ResultValue other_result(other_type);

	ASSERT_EQ(FunctionDialectOperationType::Detail::GetTypesFromResult(Vector<const ResultValue*>()).GetSize(), 0);

	auto types = FunctionDialectOperationType::Detail::GetTypesFromResult(Vector<const ResultValue*>({&boolean_result1, &other_result, &boolean_result2}));
	ASSERT_EQ(types.GetSize(), 3);
	ASSERT_EQ(types[0], &boolean_type);
	ASSERT_EQ(types[1], &other_type);
	ASSERT_EQ(types[2], &boolean_type);
}