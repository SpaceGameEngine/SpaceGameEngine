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
#include "Dialect/ControlFlowDialect.h"
#include "Dialect/BaseDialect.h"
#include "Context.h"
#include "Value.h"
#include "gtest/gtest.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;
using namespace SpaceGameEngine::CommonIntermediateRepresentation::Dialects;

inline Operation BuildYieldOperationForTestControlFlowDialect(OperationType& yield_operation_type, const Vector<ResultValue*>& values)
{
	OperationBuilder builder(yield_operation_type);
	for (auto iter = values.GetConstBegin(); iter != values.GetConstEnd(); ++iter)
		builder.AddArgument<ReferenceValue>(**iter);
	return builder.Build();
}

// Each element of `yields` produces one yield operation in the returned list.
inline List<Operation> MakeYieldOperationsForTestControlFlowDialect(OperationType& yield_operation_type, const Vector<Vector<ResultValue*>>& yields)
{
	List<Operation> operations;
	for (auto iter = yields.GetConstBegin(); iter != yields.GetConstEnd(); ++iter)
		operations.EmplaceBack(BuildYieldOperationForTestControlFlowDialect(yield_operation_type, *iter));
	return operations;
}

TEST(ControlFlowDialect, ConstructionTest)
{
	Context context;
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();

	ASSERT_EQ(dialect.GetName(), SGE_STR("ControlFlow"));
	ASSERT_EQ(&dialect.GetBelongedContext(), &context);
	ASSERT_TRUE(context.HasDialectByName(SGE_STR("ControlFlow")));
	ASSERT_EQ(&context.GetDialectByName(SGE_STR("ControlFlow")), &dialect);
}

TEST(ControlFlowDialect, OperationTypesTest)
{
	Context context;
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();

	ASSERT_TRUE(dialect.HasOperationType<ControlFlowDialectOperationType::IfOperationType>());
	ASSERT_TRUE(dialect.HasOperationType<ControlFlowDialectOperationType::WhileOperationType>());
	ASSERT_TRUE(dialect.HasOperationType<ControlFlowDialectOperationType::YieldOperationType>());
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("If")));
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("While")));
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("Yield")));
	ASSERT_FALSE(dialect.HasOperationTypeByName(SGE_STR("None")));

	OperationType& if_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>();
	OperationType& while_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::WhileOperationType>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();

	ASSERT_EQ(if_operation_type.GetName(), SGE_STR("If"));
	ASSERT_EQ(while_operation_type.GetName(), SGE_STR("While"));
	ASSERT_EQ(yield_operation_type.GetName(), SGE_STR("Yield"));
	ASSERT_EQ(&if_operation_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&while_operation_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&yield_operation_type.GetBelongedDialect(), &dialect);

	ASSERT_TRUE(ControlFlowDialectOperationType::IfOperationType::IsInstance(if_operation_type));
	ASSERT_FALSE(ControlFlowDialectOperationType::IfOperationType::IsInstance(while_operation_type));
	ASSERT_FALSE(ControlFlowDialectOperationType::IfOperationType::IsInstance(yield_operation_type));
	ASSERT_TRUE(ControlFlowDialectOperationType::WhileOperationType::IsInstance(while_operation_type));
	ASSERT_FALSE(ControlFlowDialectOperationType::WhileOperationType::IsInstance(if_operation_type));
	ASSERT_FALSE(ControlFlowDialectOperationType::WhileOperationType::IsInstance(yield_operation_type));
	ASSERT_TRUE(ControlFlowDialectOperationType::YieldOperationType::IsInstance(yield_operation_type));
	ASSERT_FALSE(ControlFlowDialectOperationType::YieldOperationType::IsInstance(if_operation_type));
	ASSERT_FALSE(ControlFlowDialectOperationType::YieldOperationType::IsInstance(while_operation_type));
	ASSERT_EQ(if_operation_type.GetTypeId(), GetTypeId<ControlFlowDialectOperationType::IfOperationType>());
	ASSERT_EQ(while_operation_type.GetTypeId(), GetTypeId<ControlFlowDialectOperationType::WhileOperationType>());
	ASSERT_EQ(yield_operation_type.GetTypeId(), GetTypeId<ControlFlowDialectOperationType::YieldOperationType>());

	ASSERT_TRUE(if_operation_type.HasInterface<InferReturnTypeOperationTypeInterface>());
	ASSERT_TRUE(while_operation_type.HasInterface<InferReturnTypeOperationTypeInterface>());
	ASSERT_FALSE(yield_operation_type.HasInterface<InferReturnTypeOperationTypeInterface>());
}

TEST(ControlFlowDialect, DynamicCastTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<ControlFlowDialect>();

	ASSERT_TRUE(ControlFlowDialect::IsInstance(dialect));
	ASSERT_EQ(DynamicCast<ControlFlowDialect>(dialect), &dialect);
	ASSERT_EQ(dialect.GetTypeId(), GetTypeId<ControlFlowDialect>());
}

TEST(IfOperationType, VerifyArgumentsTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const OperationType& if_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue boolean_result(boolean_type);
	ResultValue void_result(void_type);
	ReferenceValue condition(boolean_result);
	ReferenceValue void_condition(void_result);
	BooleanValue literal_condition(true);
	IntegerValue integer_value(1);

	BlockValue empty_block(List<Operation>{});
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}}));
	BlockValue another_boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}}));
	BlockValue void_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&void_result}}));
	BlockValue multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}, {&boolean_result}}));
	BlockValue empty_yield_first_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>(), Vector<ResultValue*>({&boolean_result})})));

	List<Operation> invalid_operations;
	invalid_operations.EmplaceBack(OperationBuilder(yield_operation_type).AddArgument<IntegerValue>(1).Build());
	BlockValue invalid_block(std::move(invalid_operations));

	// then only
	ASSERT_TRUE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &empty_block})));
	ASSERT_TRUE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block})));

	// then & else
	ASSERT_TRUE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &another_boolean_block})));
	ASSERT_TRUE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &empty_block, &empty_block})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &void_block})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &empty_block})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &integer_value})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &invalid_block})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &multiple_yield_block})));

	// argument size
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &boolean_block, &boolean_block})));

	// condition
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&literal_condition, &boolean_block})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&void_condition, &boolean_block})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&boolean_result, &boolean_block})));

	// then block
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &integer_value})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &invalid_block})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &multiple_yield_block})));
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &empty_yield_first_multiple_yield_block})));
}

TEST(IfOperationType, VerifyResultsTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const OperationType& if_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue condition_result(boolean_type);
	ReferenceValue condition(condition_result);
	ResultValue boolean_result1(boolean_type);
	ResultValue boolean_result2(boolean_type);
	ResultValue void_result(void_type);

	BlockValue empty_block(List<Operation>{});
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}}));
	BlockValue boolean_void_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result, &void_result}}));

	const Vector<const Value*> empty_block_arguments({&condition, &empty_block});
	ASSERT_TRUE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&void_result}), empty_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>(), empty_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), empty_block_arguments));

	const Vector<const Value*> boolean_block_arguments({&condition, &boolean_block});
	ASSERT_TRUE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), boolean_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>(), boolean_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&void_result}), boolean_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1, &boolean_result2}), boolean_block_arguments));

	const Vector<const Value*> boolean_void_block_arguments({&condition, &boolean_void_block});
	ASSERT_TRUE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1, &void_result}), boolean_void_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&void_result, &boolean_result1}), boolean_void_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), boolean_void_block_arguments));
}

TEST(IfOperationType, InferReturnTypesTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const InferReturnTypeOperationTypeInterface& infer_interface = dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>().GetInterface<InferReturnTypeOperationTypeInterface>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue condition_result(boolean_type);
	ReferenceValue condition(condition_result);
	ResultValue void_result(void_type);

	BlockValue empty_block(List<Operation>{});
	BlockValue empty_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})));
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}}));
	BlockValue boolean_void_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result, &void_result}}));
	BlockValue multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}, {&condition_result}}));

	auto empty_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &empty_block}));
	ASSERT_TRUE(empty_block_result.HasValue());
	ASSERT_EQ(empty_block_result.Get().GetSize(), 1);
	ASSERT_EQ(empty_block_result.Get()[0], &void_type);

	auto empty_yield_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &empty_yield_block}));
	ASSERT_TRUE(empty_yield_block_result.HasValue());
	ASSERT_EQ(empty_yield_block_result.Get().GetSize(), 1);
	ASSERT_EQ(empty_yield_block_result.Get()[0], &void_type);

	auto boolean_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_block}));
	ASSERT_TRUE(boolean_block_result.HasValue());
	ASSERT_EQ(boolean_block_result.Get().GetSize(), 1);
	ASSERT_EQ(boolean_block_result.Get()[0], &boolean_type);

	auto boolean_void_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_void_block}));
	ASSERT_TRUE(boolean_void_block_result.HasValue());
	ASSERT_EQ(boolean_void_block_result.Get().GetSize(), 2);
	ASSERT_EQ(boolean_void_block_result.Get()[0], &boolean_type);
	ASSERT_EQ(boolean_void_block_result.Get()[1], &void_type);

	auto multiple_yield_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &multiple_yield_block}));
	ASSERT_TRUE(multiple_yield_block_result.HasValue());
	ASSERT_EQ(multiple_yield_block_result.Get().GetSize(), 0);

	// the else block does not affect the inferred types
	auto with_else_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_block, &empty_block}));
	ASSERT_TRUE(with_else_result.HasValue());
	ASSERT_EQ(with_else_result.Get().GetSize(), 1);
	ASSERT_EQ(with_else_result.Get()[0], &boolean_type);
}

TEST(IfOperationType, BuildOperationTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	OperationType& if_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue condition_result(boolean_type);
	ResultValue then_result(boolean_type);
	ResultValue else_result(boolean_type);
	ResultValue void_result(void_type);

	Operation then_only_op = OperationBuilder(if_operation_type)
								 .AddArgument<ReferenceValue>(condition_result)
								 .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
								 .InferReturnValues()
								 .Build();
	ASSERT_EQ(&then_only_op.GetOperationType(), &if_operation_type);
	ASSERT_EQ(then_only_op.GetArgumentSize(), 2);
	ASSERT_EQ(then_only_op.GetResultSize(), 1);
	ASSERT_EQ(&then_only_op.GetResult(0).GetType(), &boolean_type);
	ASSERT_EQ(then_only_op.GetResult(0).GetBelongedOperation(), &then_only_op);
	ASSERT_TRUE(then_only_op.Verify());

	Operation if_else_op = OperationBuilder(if_operation_type)
							   .AddArgument<ReferenceValue>(condition_result)
							   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
							   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&else_result}}))
							   .InferReturnValues()
							   .Build();
	ASSERT_EQ(if_else_op.GetArgumentSize(), 3);
	ASSERT_EQ(if_else_op.GetResultSize(), 1);
	ASSERT_EQ(&if_else_op.GetResult(0).GetType(), &boolean_type);
	ASSERT_TRUE(if_else_op.Verify());

	Operation void_op = OperationBuilder(if_operation_type)
							.AddArgument<ReferenceValue>(condition_result)
							.AddArgument<BlockValue>(List<Operation>{})
							.InferReturnValues()
							.Build();
	ASSERT_EQ(void_op.GetResultSize(), 1);
	ASSERT_EQ(&void_op.GetResult(0).GetType(), &void_type);
	ASSERT_TRUE(void_op.Verify());

	Operation mismatched_else_op = OperationBuilder(if_operation_type)
									   .AddArgument<ReferenceValue>(condition_result)
									   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
									   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&void_result}}))
									   .InferReturnValues()
									   .Build();
	ASSERT_FALSE(mismatched_else_op.Verify());

	Operation wrong_result_op = OperationBuilder(if_operation_type)
									.AddArgument<ReferenceValue>(condition_result)
									.AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
									.AddResult(void_type)
									.Build();
	ASSERT_FALSE(wrong_result_op.Verify());

	Operation no_result_op = OperationBuilder(if_operation_type)
								 .AddArgument<ReferenceValue>(condition_result)
								 .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
								 .Build();
	ASSERT_FALSE(no_result_op.Verify());

	Operation literal_condition_op = OperationBuilder(if_operation_type)
										 .AddArgument<BooleanValue>(true)
										 .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
										 .AddResult(boolean_type)
										 .Build();
	ASSERT_FALSE(literal_condition_op.Verify());
}

TEST(WhileOperationType, VerifyArgumentsTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const OperationType& while_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::WhileOperationType>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue boolean_result(boolean_type);
	ResultValue void_result(void_type);
	ReferenceValue condition(boolean_result);
	ReferenceValue void_condition(void_result);
	BooleanValue literal_condition(true);
	IntegerValue integer_value(1);

	BlockValue empty_block(List<Operation>{});
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}}));
	BlockValue void_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&void_result}}));
	BlockValue multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}, {&boolean_result}}));
	BlockValue empty_yield_first_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>(), Vector<ResultValue*>({&boolean_result})})));

	List<Operation> invalid_operations;
	invalid_operations.EmplaceBack(OperationBuilder(yield_operation_type).AddArgument<IntegerValue>(1).Build());
	BlockValue invalid_block(std::move(invalid_operations));

	ASSERT_TRUE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &empty_block})));
	ASSERT_TRUE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block})));
	ASSERT_TRUE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &void_block})));

	// argument size
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition})));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &boolean_block})));

	// condition
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&literal_condition, &boolean_block})));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&void_condition, &boolean_block})));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&boolean_result, &boolean_block})));

	// body block
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &integer_value})));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &invalid_block})));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &multiple_yield_block})));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &empty_yield_first_multiple_yield_block})));
}

TEST(WhileOperationType, VerifyResultsTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const OperationType& while_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::WhileOperationType>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue condition_result(boolean_type);
	ReferenceValue condition(condition_result);
	ResultValue boolean_result1(boolean_type);
	ResultValue boolean_result2(boolean_type);
	ResultValue void_result(void_type);

	BlockValue empty_block(List<Operation>{});
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}}));
	BlockValue boolean_void_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result, &void_result}}));

	const Vector<const Value*> empty_block_arguments({&condition, &empty_block});
	ASSERT_TRUE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&void_result}), empty_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>(), empty_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), empty_block_arguments));

	const Vector<const Value*> boolean_block_arguments({&condition, &boolean_block});
	ASSERT_TRUE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), boolean_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>(), boolean_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&void_result}), boolean_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1, &boolean_result2}), boolean_block_arguments));

	const Vector<const Value*> boolean_void_block_arguments({&condition, &boolean_void_block});
	ASSERT_TRUE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1, &void_result}), boolean_void_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&void_result, &boolean_result1}), boolean_void_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), boolean_void_block_arguments));
}

TEST(WhileOperationType, InferReturnTypesTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const InferReturnTypeOperationTypeInterface& infer_interface = dialect.GetOperationType<ControlFlowDialectOperationType::WhileOperationType>().GetInterface<InferReturnTypeOperationTypeInterface>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue condition_result(boolean_type);
	ReferenceValue condition(condition_result);
	ResultValue void_result(void_type);

	BlockValue empty_block(List<Operation>{});
	BlockValue empty_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})));
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}}));
	BlockValue boolean_void_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result, &void_result}}));
	BlockValue multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}, {&condition_result}}));

	auto empty_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &empty_block}));
	ASSERT_TRUE(empty_block_result.HasValue());
	ASSERT_EQ(empty_block_result.Get().GetSize(), 1);
	ASSERT_EQ(empty_block_result.Get()[0], &void_type);

	auto empty_yield_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &empty_yield_block}));
	ASSERT_TRUE(empty_yield_block_result.HasValue());
	ASSERT_EQ(empty_yield_block_result.Get().GetSize(), 1);
	ASSERT_EQ(empty_yield_block_result.Get()[0], &void_type);

	auto boolean_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_block}));
	ASSERT_TRUE(boolean_block_result.HasValue());
	ASSERT_EQ(boolean_block_result.Get().GetSize(), 1);
	ASSERT_EQ(boolean_block_result.Get()[0], &boolean_type);

	auto boolean_void_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_void_block}));
	ASSERT_TRUE(boolean_void_block_result.HasValue());
	ASSERT_EQ(boolean_void_block_result.Get().GetSize(), 2);
	ASSERT_EQ(boolean_void_block_result.Get()[0], &boolean_type);
	ASSERT_EQ(boolean_void_block_result.Get()[1], &void_type);

	auto multiple_yield_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &multiple_yield_block}));
	ASSERT_TRUE(multiple_yield_block_result.HasValue());
	ASSERT_EQ(multiple_yield_block_result.Get().GetSize(), 0);
}

TEST(WhileOperationType, BuildOperationTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	OperationType& while_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::WhileOperationType>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue condition_result(boolean_type);
	ResultValue body_result(boolean_type);

	Operation op = OperationBuilder(while_operation_type)
					   .AddArgument<ReferenceValue>(condition_result)
					   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&body_result}}))
					   .InferReturnValues()
					   .Build();
	ASSERT_EQ(&op.GetOperationType(), &while_operation_type);
	ASSERT_EQ(op.GetArgumentSize(), 2);
	ASSERT_EQ(op.GetResultSize(), 1);
	ASSERT_EQ(&op.GetResult(0).GetType(), &boolean_type);
	ASSERT_EQ(op.GetResult(0).GetBelongedOperation(), &op);
	ASSERT_TRUE(op.Verify());

	Operation void_op = OperationBuilder(while_operation_type)
							.AddArgument<ReferenceValue>(condition_result)
							.AddArgument<BlockValue>(List<Operation>{})
							.InferReturnValues()
							.Build();
	ASSERT_EQ(void_op.GetResultSize(), 1);
	ASSERT_EQ(&void_op.GetResult(0).GetType(), &void_type);
	ASSERT_TRUE(void_op.Verify());

	Operation extra_block_op = OperationBuilder(while_operation_type)
								   .AddArgument<ReferenceValue>(condition_result)
								   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&body_result}}))
								   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&body_result}}))
								   .AddResult(boolean_type)
								   .Build();
	ASSERT_FALSE(extra_block_op.Verify());

	Operation wrong_result_op = OperationBuilder(while_operation_type)
									.AddArgument<ReferenceValue>(condition_result)
									.AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&body_result}}))
									.AddResult(void_type)
									.Build();
	ASSERT_FALSE(wrong_result_op.Verify());

	Operation no_result_op = OperationBuilder(while_operation_type)
								 .AddArgument<ReferenceValue>(condition_result)
								 .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&body_result}}))
								 .Build();
	ASSERT_FALSE(no_result_op.Verify());

	Operation literal_condition_op = OperationBuilder(while_operation_type)
										 .AddArgument<BooleanValue>(true)
										 .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&body_result}}))
										 .AddResult(boolean_type)
										 .Build();
	ASSERT_FALSE(literal_condition_op.Verify());
}

TEST(YieldOperationType, VerifyArgumentsTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	const OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue boolean_result(boolean_type);
	ResultValue void_result(void_type);
	ReferenceValue boolean_reference(boolean_result);
	ReferenceValue void_reference(void_result);
	BooleanValue boolean_value(true);
	IntegerValue integer_value(1);
	BlockValue block_value(List<Operation>{});

	ASSERT_TRUE(yield_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_TRUE(yield_operation_type.VerifyArguments(Vector<const Value*>({&boolean_reference})));
	ASSERT_TRUE(yield_operation_type.VerifyArguments(Vector<const Value*>({&boolean_reference, &void_reference})));
	ASSERT_FALSE(yield_operation_type.VerifyArguments(Vector<const Value*>({&boolean_value})));
	ASSERT_FALSE(yield_operation_type.VerifyArguments(Vector<const Value*>({&boolean_result})));
	ASSERT_FALSE(yield_operation_type.VerifyArguments(Vector<const Value*>({&block_value})));
	ASSERT_FALSE(yield_operation_type.VerifyArguments(Vector<const Value*>({&boolean_reference, &integer_value})));
}

TEST(YieldOperationType, BuildOperationTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();

	ResultValue boolean_result(boolean_type);

	Operation empty_op = OperationBuilder(yield_operation_type).InferReturnValues().Build();
	ASSERT_EQ(empty_op.GetArgumentSize(), 0);
	ASSERT_EQ(empty_op.GetResultSize(), 0);
	ASSERT_TRUE(empty_op.Verify());

	Operation op = OperationBuilder(yield_operation_type).AddArgument<ReferenceValue>(boolean_result).Build();
	ASSERT_EQ(op.GetArgumentSize(), 1);
	ASSERT_EQ(&DynamicCast<const ReferenceValue>(op.GetArgument(0))->GetResultValue(), &boolean_result);
	ASSERT_EQ(boolean_result.GetFirstReference(), &op.GetArgument(0));
	ASSERT_TRUE(op.Verify());

	Operation wrong_argument_op = OperationBuilder(yield_operation_type).AddArgument<BooleanValue>(true).Build();
	ASSERT_FALSE(wrong_argument_op.Verify());
}

TEST(GetYieldValueTypesFromBlock, Test)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const Type& boolean_type = base_dialect.GetType<BaseDialectType::BooleanType>();
	const Type& void_type = base_dialect.GetType<BaseDialectType::VoidType>();

	ResultValue boolean_result(boolean_type);
	ResultValue void_result(void_type);

	BlockValue empty_block(List<Operation>{});
	auto empty_block_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_block, context);
	ASSERT_EQ(empty_block_types.GetSize(), 1);
	ASSERT_EQ(empty_block_types[0], &void_type);

	BlockValue empty_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})));
	auto empty_yield_block_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_yield_block, context);
	ASSERT_EQ(empty_yield_block_types.GetSize(), 1);
	ASSERT_EQ(empty_yield_block_types[0], &void_type);

	BlockValue boolean_void_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result, &void_result}}));
	auto boolean_void_block_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(boolean_void_block, context);
	ASSERT_EQ(boolean_void_block_types.GetSize(), 2);
	ASSERT_EQ(boolean_void_block_types[0], &boolean_type);
	ASSERT_EQ(boolean_void_block_types[1], &void_type);

	List<Operation> non_yield_operations;
	non_yield_operations.EmplaceBack(OperationBuilder(dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>()).Build());
	non_yield_operations.EmplaceBack(BuildYieldOperationForTestControlFlowDialect(yield_operation_type, {&boolean_result}));
	BlockValue non_yield_operations_block(std::move(non_yield_operations));
	auto non_yield_operations_block_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(non_yield_operations_block, context);
	ASSERT_EQ(non_yield_operations_block_types.GetSize(), 1);
	ASSERT_EQ(non_yield_operations_block_types[0], &boolean_type);

	BlockValue same_types_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}, {&boolean_result}}));
	ASSERT_EQ(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(same_types_multiple_yield_block, context).GetSize(), 0);

	BlockValue different_types_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}, {&void_result}}));
	ASSERT_EQ(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(different_types_multiple_yield_block, context).GetSize(), 0);

	BlockValue empty_yield_first_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>(), Vector<ResultValue*>({&boolean_result})})));
	ASSERT_EQ(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_yield_first_multiple_yield_block, context).GetSize(), 0);

	BlockValue empty_yield_last_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>({&boolean_result}), Vector<ResultValue*>()})));
	ASSERT_EQ(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_yield_last_multiple_yield_block, context).GetSize(), 0);

	BlockValue empty_yields_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>(), Vector<ResultValue*>()})));
	ASSERT_EQ(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_yields_multiple_yield_block, context).GetSize(), 0);
}
