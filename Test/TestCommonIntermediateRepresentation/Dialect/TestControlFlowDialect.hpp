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

class TypeForTestControlFlowDialect : public Type, public DynamicCastHelperForDerived<TypeForTestControlFlowDialect, Type>
{
public:
	friend class Dialect;

	inline TypeForTestControlFlowDialect(Dialect& dialect)
		: Type(SGE_STR("TypeForTestControlFlowDialect"), dialect)
	{
	}

	using DynamicCastHelperForDerived<TypeForTestControlFlowDialect, Type>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, TypeForTestControlFlowDialect);
SGE_DEFINE_TYPE_ID(, TypeForTestControlFlowDialect);

// provides a type which is different from the types in BaseDialect
class DialectForTestControlFlowDialect : public Dialect, public DynamicCastHelperForDerived<DialectForTestControlFlowDialect, Dialect>
{
public:
	friend class Context;

	inline DialectForTestControlFlowDialect(Context& context)
		: Dialect(SGE_STR("DialectForTestControlFlowDialect"), context)
	{
		AddType<TypeForTestControlFlowDialect>();
	}

	using DynamicCastHelperForDerived<DialectForTestControlFlowDialect, Dialect>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, DialectForTestControlFlowDialect);
SGE_DEFINE_TYPE_ID(, DialectForTestControlFlowDialect);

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

	ASSERT_TRUE(if_operation_type.HasInterface<GetRunnableBlockOperationTypeInterface>());
	ASSERT_TRUE(while_operation_type.HasInterface<GetRunnableBlockOperationTypeInterface>());
	ASSERT_FALSE(yield_operation_type.HasInterface<GetRunnableBlockOperationTypeInterface>());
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
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);
	ReferenceValue condition(boolean_result);
	ReferenceValue other_condition(other_result);
	BooleanValue literal_condition(true);
	IntegerValue integer_value(1);

	BlockValue empty_block(List<Operation>{});
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}}));
	BlockValue another_boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}}));
	BlockValue other_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&other_result}}));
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
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &other_block})));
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
	ASSERT_FALSE(if_operation_type.VerifyArguments(Vector<const Value*>({&other_condition, &boolean_block})));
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
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue condition_result(boolean_type);
	ReferenceValue condition(condition_result);
	ResultValue boolean_result1(boolean_type);
	ResultValue boolean_result2(boolean_type);
	ResultValue other_result(other_type);

	BlockValue empty_block(List<Operation>{});
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}}));
	BlockValue boolean_other_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result, &other_result}}));

	const Vector<const Value*> empty_block_arguments({&condition, &empty_block});
	ASSERT_TRUE(if_operation_type.VerifyResults(Vector<const ResultValue*>(), empty_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&other_result}), empty_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), empty_block_arguments));

	const Vector<const Value*> boolean_block_arguments({&condition, &boolean_block});
	ASSERT_TRUE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), boolean_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>(), boolean_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&other_result}), boolean_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1, &boolean_result2}), boolean_block_arguments));

	const Vector<const Value*> boolean_other_block_arguments({&condition, &boolean_other_block});
	ASSERT_TRUE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1, &other_result}), boolean_other_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&other_result, &boolean_result1}), boolean_other_block_arguments));
	ASSERT_FALSE(if_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), boolean_other_block_arguments));
}

TEST(IfOperationType, InferReturnTypesTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const InferReturnTypeOperationTypeInterface& infer_interface = dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>().GetInterface<InferReturnTypeOperationTypeInterface>();
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue condition_result(boolean_type);
	ReferenceValue condition(condition_result);
	ResultValue other_result(other_type);

	BlockValue empty_block(List<Operation>{});
	BlockValue empty_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})));
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}}));
	BlockValue boolean_other_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result, &other_result}}));
	BlockValue multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}, {&condition_result}}));

	auto empty_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &empty_block}));
	ASSERT_TRUE(empty_block_result.HasValue());
	ASSERT_EQ(empty_block_result.Get().GetSize(), 0);

	auto empty_yield_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &empty_yield_block}));
	ASSERT_TRUE(empty_yield_block_result.HasValue());
	ASSERT_EQ(empty_yield_block_result.Get().GetSize(), 0);

	auto boolean_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_block}));
	ASSERT_TRUE(boolean_block_result.HasValue());
	ASSERT_EQ(boolean_block_result.Get().GetSize(), 1);
	ASSERT_EQ(boolean_block_result.Get()[0], &boolean_type);

	auto boolean_other_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_other_block}));
	ASSERT_TRUE(boolean_other_block_result.HasValue());
	ASSERT_EQ(boolean_other_block_result.Get().GetSize(), 2);
	ASSERT_EQ(boolean_other_block_result.Get()[0], &boolean_type);
	ASSERT_EQ(boolean_other_block_result.Get()[1], &other_type);

	auto multiple_yield_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &multiple_yield_block}));
	ASSERT_FALSE(multiple_yield_block_result.HasValue());

	// the else block does not affect the inferred types
	auto with_else_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_block, &empty_block}));
	ASSERT_TRUE(with_else_result.HasValue());
	ASSERT_EQ(with_else_result.Get().GetSize(), 1);
	ASSERT_EQ(with_else_result.Get()[0], &boolean_type);
}

TEST(IfOperationType, GetRunnableBlocksTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	OperationType& if_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>();
	const GetRunnableBlockOperationTypeInterface& runnable_block_interface = if_operation_type.GetInterface<GetRunnableBlockOperationTypeInterface>();
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));

	ResultValue condition_result(boolean_type);
	ResultValue then_result(boolean_type);
	ResultValue else_result(boolean_type);

	Operation then_only_op = OperationBuilder(if_operation_type)
								 .AddArgument<ReferenceValue>(condition_result)
								 .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
								 .InferReturnValues()
								 .Build();
	auto then_only_blocks = runnable_block_interface.GetRunnableBlocks(then_only_op);
	ASSERT_EQ(then_only_blocks.GetSize(), 1);
	ASSERT_EQ(then_only_blocks[0], then_only_op.GetArguments()[1]);

	Operation if_else_op = OperationBuilder(if_operation_type)
							   .AddArgument<ReferenceValue>(condition_result)
							   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
							   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&else_result}}))
							   .InferReturnValues()
							   .Build();
	auto if_else_blocks = runnable_block_interface.GetRunnableBlocks(if_else_op);
	ASSERT_EQ(if_else_blocks.GetSize(), 2);
	ASSERT_EQ(if_else_blocks[0], if_else_op.GetArguments()[1]);
	ASSERT_EQ(if_else_blocks[1], if_else_op.GetArguments()[2]);
	ASSERT_NE(if_else_blocks[0], if_else_blocks[1]);
}

TEST(IfOperationType, BuildOperationTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	OperationType& if_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>();
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue condition_result(boolean_type);
	ResultValue then_result(boolean_type);
	ResultValue else_result(boolean_type);
	ResultValue other_result(other_type);

	Operation then_only_op = OperationBuilder(if_operation_type)
								 .AddArgument<ReferenceValue>(condition_result)
								 .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
								 .InferReturnValues()
								 .Build();
	ASSERT_EQ(&then_only_op.GetOperationType(), &if_operation_type);
	ASSERT_EQ(then_only_op.GetArguments().GetSize(), 2);
	ASSERT_EQ(then_only_op.GetResults().GetSize(), 1);
	ASSERT_EQ(&then_only_op.GetResults()[0]->GetType(), &boolean_type);
	ASSERT_EQ(then_only_op.GetResults()[0]->GetBelongedOperation(), &then_only_op);
	ASSERT_TRUE(then_only_op.Verify());

	Operation if_else_op = OperationBuilder(if_operation_type)
							   .AddArgument<ReferenceValue>(condition_result)
							   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
							   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&else_result}}))
							   .InferReturnValues()
							   .Build();
	ASSERT_EQ(if_else_op.GetArguments().GetSize(), 3);
	ASSERT_EQ(if_else_op.GetResults().GetSize(), 1);
	ASSERT_EQ(&if_else_op.GetResults()[0]->GetType(), &boolean_type);
	ASSERT_TRUE(if_else_op.Verify());

	Operation empty_block_op = OperationBuilder(if_operation_type)
								   .AddArgument<ReferenceValue>(condition_result)
								   .AddArgument<BlockValue>(List<Operation>{})
								   .InferReturnValues()
								   .Build();
	ASSERT_EQ(empty_block_op.GetResults().GetSize(), 0);
	ASSERT_TRUE(empty_block_op.Verify());

	Operation multiple_yield_op = OperationBuilder(if_operation_type)
									  .AddArgument<ReferenceValue>(condition_result)
									  .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}, {&then_result}}))
									  .InferReturnValues()
									  .Build();
	ASSERT_EQ(multiple_yield_op.GetResults().GetSize(), 0);
	ASSERT_FALSE(multiple_yield_op.Verify());

	Operation mismatched_else_op = OperationBuilder(if_operation_type)
									   .AddArgument<ReferenceValue>(condition_result)
									   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
									   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&other_result}}))
									   .InferReturnValues()
									   .Build();
	ASSERT_EQ(mismatched_else_op.GetResults().GetSize(), 0);
	ASSERT_FALSE(mismatched_else_op.Verify());

	Operation wrong_result_op = OperationBuilder(if_operation_type)
									.AddArgument<ReferenceValue>(condition_result)
									.AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&then_result}}))
									.AddResult(other_type)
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
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);
	ReferenceValue condition(boolean_result);
	ReferenceValue other_condition(other_result);
	BooleanValue literal_condition(true);
	IntegerValue integer_value(1);

	BlockValue empty_block(List<Operation>{});
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}}));
	BlockValue other_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&other_result}}));
	BlockValue multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}, {&boolean_result}}));
	BlockValue empty_yield_first_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>(), Vector<ResultValue*>({&boolean_result})})));

	List<Operation> invalid_operations;
	invalid_operations.EmplaceBack(OperationBuilder(yield_operation_type).AddArgument<IntegerValue>(1).Build());
	BlockValue invalid_block(std::move(invalid_operations));

	ASSERT_TRUE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &empty_block})));
	ASSERT_TRUE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block})));
	ASSERT_TRUE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &other_block})));

	// argument size
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition})));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&condition, &boolean_block, &boolean_block})));

	// condition
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&literal_condition, &boolean_block})));
	ASSERT_FALSE(while_operation_type.VerifyArguments(Vector<const Value*>({&other_condition, &boolean_block})));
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
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue condition_result(boolean_type);
	ReferenceValue condition(condition_result);
	ResultValue boolean_result1(boolean_type);
	ResultValue boolean_result2(boolean_type);
	ResultValue other_result(other_type);

	BlockValue empty_block(List<Operation>{});
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}}));
	BlockValue boolean_other_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result, &other_result}}));

	const Vector<const Value*> empty_block_arguments({&condition, &empty_block});
	ASSERT_TRUE(while_operation_type.VerifyResults(Vector<const ResultValue*>(), empty_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&other_result}), empty_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), empty_block_arguments));

	const Vector<const Value*> boolean_block_arguments({&condition, &boolean_block});
	ASSERT_TRUE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), boolean_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>(), boolean_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&other_result}), boolean_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1, &boolean_result2}), boolean_block_arguments));

	const Vector<const Value*> boolean_other_block_arguments({&condition, &boolean_other_block});
	ASSERT_TRUE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1, &other_result}), boolean_other_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&other_result, &boolean_result1}), boolean_other_block_arguments));
	ASSERT_FALSE(while_operation_type.VerifyResults(Vector<const ResultValue*>({&boolean_result1}), boolean_other_block_arguments));
}

TEST(WhileOperationType, InferReturnTypesTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	const InferReturnTypeOperationTypeInterface& infer_interface = dialect.GetOperationType<ControlFlowDialectOperationType::WhileOperationType>().GetInterface<InferReturnTypeOperationTypeInterface>();
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue condition_result(boolean_type);
	ReferenceValue condition(condition_result);
	ResultValue other_result(other_type);

	BlockValue empty_block(List<Operation>{});
	BlockValue empty_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})));
	BlockValue boolean_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}}));
	BlockValue boolean_other_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result, &other_result}}));
	BlockValue multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&condition_result}, {&condition_result}}));

	auto empty_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &empty_block}));
	ASSERT_TRUE(empty_block_result.HasValue());
	ASSERT_EQ(empty_block_result.Get().GetSize(), 0);

	auto empty_yield_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &empty_yield_block}));
	ASSERT_TRUE(empty_yield_block_result.HasValue());
	ASSERT_EQ(empty_yield_block_result.Get().GetSize(), 0);

	auto boolean_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_block}));
	ASSERT_TRUE(boolean_block_result.HasValue());
	ASSERT_EQ(boolean_block_result.Get().GetSize(), 1);
	ASSERT_EQ(boolean_block_result.Get()[0], &boolean_type);

	auto boolean_other_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &boolean_other_block}));
	ASSERT_TRUE(boolean_other_block_result.HasValue());
	ASSERT_EQ(boolean_other_block_result.Get().GetSize(), 2);
	ASSERT_EQ(boolean_other_block_result.Get()[0], &boolean_type);
	ASSERT_EQ(boolean_other_block_result.Get()[1], &other_type);

	auto multiple_yield_block_result = infer_interface.InferReturnTypes(Vector<const Value*>({&condition, &multiple_yield_block}));
	ASSERT_FALSE(multiple_yield_block_result.HasValue());
}

TEST(WhileOperationType, GetRunnableBlocksTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	OperationType& while_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::WhileOperationType>();
	const GetRunnableBlockOperationTypeInterface& runnable_block_interface = while_operation_type.GetInterface<GetRunnableBlockOperationTypeInterface>();
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));

	ResultValue condition_result(boolean_type);
	ResultValue body_result(boolean_type);

	Operation op = OperationBuilder(while_operation_type)
					   .AddArgument<ReferenceValue>(condition_result)
					   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&body_result}}))
					   .InferReturnValues()
					   .Build();
	auto blocks = runnable_block_interface.GetRunnableBlocks(op);
	ASSERT_EQ(blocks.GetSize(), 1);
	ASSERT_EQ(blocks[0], op.GetArguments()[1]);
}

TEST(WhileOperationType, BuildOperationTest)
{
	Context context;
	BaseDialect& base_dialect = context.AddDialect<BaseDialect>();
	ControlFlowDialect& dialect = context.AddDialect<ControlFlowDialect>();
	OperationType& yield_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::YieldOperationType>();
	OperationType& while_operation_type = dialect.GetOperationType<ControlFlowDialectOperationType::WhileOperationType>();
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue condition_result(boolean_type);
	ResultValue body_result(boolean_type);

	Operation op = OperationBuilder(while_operation_type)
					   .AddArgument<ReferenceValue>(condition_result)
					   .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&body_result}}))
					   .InferReturnValues()
					   .Build();
	ASSERT_EQ(&op.GetOperationType(), &while_operation_type);
	ASSERT_EQ(op.GetArguments().GetSize(), 2);
	ASSERT_EQ(op.GetResults().GetSize(), 1);
	ASSERT_EQ(&op.GetResults()[0]->GetType(), &boolean_type);
	ASSERT_EQ(op.GetResults()[0]->GetBelongedOperation(), &op);
	ASSERT_TRUE(op.Verify());

	Operation empty_block_op = OperationBuilder(while_operation_type)
								   .AddArgument<ReferenceValue>(condition_result)
								   .AddArgument<BlockValue>(List<Operation>{})
								   .InferReturnValues()
								   .Build();
	ASSERT_EQ(empty_block_op.GetResults().GetSize(), 0);
	ASSERT_TRUE(empty_block_op.Verify());

	Operation multiple_yield_op = OperationBuilder(while_operation_type)
									  .AddArgument<ReferenceValue>(condition_result)
									  .AddArgument<BlockValue>(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&body_result}, {&body_result}}))
									  .InferReturnValues()
									  .Build();
	ASSERT_EQ(multiple_yield_op.GetResults().GetSize(), 0);
	ASSERT_FALSE(multiple_yield_op.Verify());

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
									.AddResult(other_type)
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
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);
	ReferenceValue boolean_reference(boolean_result);
	ReferenceValue other_reference(other_result);
	BooleanValue boolean_value(true);
	IntegerValue integer_value(1);
	BlockValue block_value(List<Operation>{});

	ASSERT_TRUE(yield_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_TRUE(yield_operation_type.VerifyArguments(Vector<const Value*>({&boolean_reference})));
	ASSERT_TRUE(yield_operation_type.VerifyArguments(Vector<const Value*>({&boolean_reference, &other_reference})));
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
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));

	ResultValue boolean_result(boolean_type);

	Operation empty_op = OperationBuilder(yield_operation_type).InferReturnValues().Build();
	ASSERT_EQ(empty_op.GetArguments().GetSize(), 0);
	ASSERT_EQ(empty_op.GetResults().GetSize(), 0);
	ASSERT_TRUE(empty_op.Verify());

	Operation op = OperationBuilder(yield_operation_type).AddArgument<ReferenceValue>(boolean_result).Build();
	ASSERT_EQ(op.GetArguments().GetSize(), 1);
	ASSERT_EQ(&DynamicCast<const ReferenceValue>(*op.GetArguments()[0])->GetResultValue(), &boolean_result);
	ASSERT_EQ(boolean_result.GetFirstReference(), op.GetArguments()[0]);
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
	const Type& boolean_type = base_dialect.GetType(SGE_STR("Boolean"));
	const Type& other_type = context.AddDialect<DialectForTestControlFlowDialect>().GetType(SGE_STR("TypeForTestControlFlowDialect"));

	ResultValue boolean_result(boolean_type);
	ResultValue other_result(other_type);

	BlockValue empty_block(List<Operation>{});
	auto empty_block_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_block);
	ASSERT_TRUE(empty_block_types.HasValue());
	ASSERT_EQ(empty_block_types.Get().GetSize(), 0);

	BlockValue empty_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>()})));
	auto empty_yield_block_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_yield_block);
	ASSERT_TRUE(empty_yield_block_types.HasValue());
	ASSERT_EQ(empty_yield_block_types.Get().GetSize(), 0);

	BlockValue boolean_other_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result, &other_result}}));
	auto boolean_other_block_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(boolean_other_block);
	ASSERT_TRUE(boolean_other_block_types.HasValue());
	ASSERT_EQ(boolean_other_block_types.Get().GetSize(), 2);
	ASSERT_EQ(boolean_other_block_types.Get()[0], &boolean_type);
	ASSERT_EQ(boolean_other_block_types.Get()[1], &other_type);

	List<Operation> non_yield_operations;
	non_yield_operations.EmplaceBack(OperationBuilder(dialect.GetOperationType<ControlFlowDialectOperationType::IfOperationType>()).Build());
	non_yield_operations.EmplaceBack(BuildYieldOperationForTestControlFlowDialect(yield_operation_type, {&boolean_result}));
	BlockValue non_yield_operations_block(std::move(non_yield_operations));
	auto non_yield_operations_block_types = ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(non_yield_operations_block);
	ASSERT_TRUE(non_yield_operations_block_types.HasValue());
	ASSERT_EQ(non_yield_operations_block_types.Get().GetSize(), 1);
	ASSERT_EQ(non_yield_operations_block_types.Get()[0], &boolean_type);

	BlockValue same_types_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}, {&boolean_result}}));
	ASSERT_FALSE(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(same_types_multiple_yield_block).HasValue());

	BlockValue different_types_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, {{&boolean_result}, {&other_result}}));
	ASSERT_FALSE(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(different_types_multiple_yield_block).HasValue());

	BlockValue empty_yield_first_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>(), Vector<ResultValue*>({&boolean_result})})));
	ASSERT_FALSE(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_yield_first_multiple_yield_block).HasValue());

	BlockValue empty_yield_last_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>({&boolean_result}), Vector<ResultValue*>()})));
	ASSERT_FALSE(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_yield_last_multiple_yield_block).HasValue());

	BlockValue empty_yields_multiple_yield_block(MakeYieldOperationsForTestControlFlowDialect(yield_operation_type, Vector<Vector<ResultValue*>>({Vector<ResultValue*>(), Vector<ResultValue*>()})));
	ASSERT_FALSE(ControlFlowDialectOperationType::Detail::GetYieldValueTypesFromBlock(empty_yields_multiple_yield_block).HasValue());
}
