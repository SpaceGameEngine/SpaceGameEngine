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
#include "SpaceMetaLanguage/HighLevelDialect.h"
#include "Context.h"
#include "Value.h"
#include "gtest/gtest.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonParser::Lexer;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;
using namespace SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage;

TEST(HighLevelDialect, ConstructionTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();

	ASSERT_EQ(dialect.GetName(), SGE_STR("SpaceMetaLanguageHighLevel"));
	ASSERT_EQ(&dialect.GetBelongedContext(), &context);
}

TEST(HighLevelDialect, TypesTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();

	ASSERT_TRUE(dialect.HasType<HighLevelDialectType::TupleType>());
	ASSERT_TRUE(dialect.HasType<HighLevelDialectType::SymbolType>());
	ASSERT_TRUE(dialect.HasTypeByName(SGE_STR("Tuple")));
	ASSERT_TRUE(dialect.HasTypeByName(SGE_STR("Symbol")));
	ASSERT_FALSE(dialect.HasTypeByName(SGE_STR("None")));

	Type& tuple_type = dialect.GetType<HighLevelDialectType::TupleType>();
	Type& symbol_type = dialect.GetType<HighLevelDialectType::SymbolType>();

	ASSERT_EQ(tuple_type.GetName(), SGE_STR("Tuple"));
	ASSERT_EQ(symbol_type.GetName(), SGE_STR("Symbol"));
	ASSERT_EQ(&tuple_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&symbol_type.GetBelongedDialect(), &dialect);

	ASSERT_TRUE(HighLevelDialectType::TupleType::IsInstance(tuple_type));
	ASSERT_FALSE(HighLevelDialectType::TupleType::IsInstance(symbol_type));
	ASSERT_TRUE(HighLevelDialectType::SymbolType::IsInstance(symbol_type));
	ASSERT_FALSE(HighLevelDialectType::SymbolType::IsInstance(tuple_type));
	ASSERT_EQ(tuple_type.GetTypeId(), GetTypeId<HighLevelDialectType::TupleType>());
	ASSERT_EQ(symbol_type.GetTypeId(), GetTypeId<HighLevelDialectType::SymbolType>());
}

TEST(HighLevelDialect, OperationTypesTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();

	ASSERT_TRUE(dialect.HasOperationType<HighLevelDialectOperationType::TupleOperationType>());
	ASSERT_TRUE(dialect.HasOperationType<HighLevelDialectOperationType::SymbolOperationType>());
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("Tuple")));
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("Symbol")));
	ASSERT_FALSE(dialect.HasOperationTypeByName(SGE_STR("None")));

	OperationType& tuple_operation_type = dialect.GetOperationType<HighLevelDialectOperationType::TupleOperationType>();
	OperationType& symbol_operation_type = dialect.GetOperationType<HighLevelDialectOperationType::SymbolOperationType>();

	ASSERT_EQ(tuple_operation_type.GetName(), SGE_STR("Tuple"));
	ASSERT_EQ(symbol_operation_type.GetName(), SGE_STR("Symbol"));
	ASSERT_EQ(&tuple_operation_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&symbol_operation_type.GetBelongedDialect(), &dialect);

	ASSERT_TRUE(HighLevelDialectOperationType::TupleOperationType::IsInstance(tuple_operation_type));
	ASSERT_FALSE(HighLevelDialectOperationType::TupleOperationType::IsInstance(symbol_operation_type));
	ASSERT_TRUE(HighLevelDialectOperationType::SymbolOperationType::IsInstance(symbol_operation_type));
	ASSERT_FALSE(HighLevelDialectOperationType::SymbolOperationType::IsInstance(tuple_operation_type));
	ASSERT_EQ(tuple_operation_type.GetTypeId(), GetTypeId<HighLevelDialectOperationType::TupleOperationType>());
	ASSERT_EQ(symbol_operation_type.GetTypeId(), GetTypeId<HighLevelDialectOperationType::SymbolOperationType>());
}

TEST(HighLevelDialect, DynamicCastTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<HighLevelDialect>();

	ASSERT_TRUE(HighLevelDialect::IsInstance(dialect));
	ASSERT_EQ(dialect.GetTypeId(), GetTypeId<HighLevelDialect>());
}

TEST(TupleOperationType, InferReturnTypesTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();
	const Type& tuple_type = dialect.GetType<HighLevelDialectType::TupleType>();
	const InferReturnTypeOperationTypeInterface& infer_interface = dialect.GetOperationType<HighLevelDialectOperationType::TupleOperationType>().GetInterface<InferReturnTypeOperationTypeInterface>();

	IntegerValue integer_value(1);
	StringValue string_value(SGE_STR("test"));

	auto empty_result = infer_interface.InferReturnTypes(Vector<const Value*>());
	ASSERT_TRUE(empty_result.HasValue());
	ASSERT_EQ(empty_result.Get().GetSize(), 1);
	ASSERT_EQ(empty_result.Get()[0], &tuple_type);

	auto result = infer_interface.InferReturnTypes(Vector<const Value*>({&integer_value, &string_value}));
	ASSERT_TRUE(result.HasValue());
	ASSERT_EQ(result.Get().GetSize(), 1);
	ASSERT_EQ(result.Get()[0], &tuple_type);
}

TEST(TupleOperationType, VerifyArgumentsTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();
	const OperationType& tuple_operation_type = dialect.GetOperationType<HighLevelDialectOperationType::TupleOperationType>();

	IntegerValue integer_value(1);
	StringValue string_value(SGE_STR("test"));
	BooleanValue boolean_value(true);

	ASSERT_TRUE(tuple_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_TRUE(tuple_operation_type.VerifyArguments(Vector<const Value*>({&integer_value})));
	ASSERT_TRUE(tuple_operation_type.VerifyArguments(Vector<const Value*>({&integer_value, &string_value, &boolean_value})));
}

TEST(TupleOperationType, VerifyResultsTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();
	const OperationType& tuple_operation_type = dialect.GetOperationType<HighLevelDialectOperationType::TupleOperationType>();
	const Type& tuple_type = dialect.GetType<HighLevelDialectType::TupleType>();
	const Type& symbol_type = dialect.GetType<HighLevelDialectType::SymbolType>();

	ResultValue tuple_result1(tuple_type);
	ResultValue tuple_result2(tuple_type);
	ResultValue symbol_result(symbol_type);

	ASSERT_TRUE(tuple_operation_type.VerifyResults(Vector<const ResultValue*>({&tuple_result1})));
	ASSERT_FALSE(tuple_operation_type.VerifyResults(Vector<const ResultValue*>()));
	ASSERT_FALSE(tuple_operation_type.VerifyResults(Vector<const ResultValue*>({&symbol_result})));
	ASSERT_FALSE(tuple_operation_type.VerifyResults(Vector<const ResultValue*>({&tuple_result1, &tuple_result2})));
	ASSERT_FALSE(tuple_operation_type.VerifyResults(Vector<const ResultValue*>({&tuple_result1, &symbol_result})));
}

TEST(TupleOperationType, BuildOperationTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();
	OperationType& tuple_operation_type = dialect.GetOperationType<HighLevelDialectOperationType::TupleOperationType>();
	const Type& tuple_type = dialect.GetType<HighLevelDialectType::TupleType>();
	const Type& symbol_type = dialect.GetType<HighLevelDialectType::SymbolType>();

	Operation empty_op = OperationBuilder(tuple_operation_type).InferReturnValues().Build();
	ASSERT_EQ(&empty_op.GetOperationType(), &tuple_operation_type);
	ASSERT_EQ(empty_op.GetArgumentSize(), 0);
	ASSERT_EQ(empty_op.GetResultSize(), 1);
	ASSERT_EQ(&empty_op.GetResult(0).GetType(), &tuple_type);
	ASSERT_EQ(empty_op.GetResult(0).GetBelongedOperation(), &empty_op);
	ASSERT_TRUE(empty_op.Verify());

	Operation op = OperationBuilder(tuple_operation_type).AddArgument<IntegerValue>(1).AddArgument<StringValue>(SGE_STR("test")).InferReturnValues().Build();
	ASSERT_EQ(op.GetArgumentSize(), 2);
	ASSERT_EQ(op.GetResultSize(), 1);
	ASSERT_EQ(&op.GetResult(0).GetType(), &tuple_type);
	ASSERT_TRUE(op.Verify());

	Operation no_result_op = OperationBuilder(tuple_operation_type).AddArgument<IntegerValue>(1).Build();
	ASSERT_EQ(no_result_op.GetResultSize(), 0);
	ASSERT_FALSE(no_result_op.Verify());

	Operation wrong_result_op = OperationBuilder(tuple_operation_type).AddResult(symbol_type).Build();
	ASSERT_FALSE(wrong_result_op.Verify());

	Operation extra_result_op = OperationBuilder(tuple_operation_type).AddResult(tuple_type).InferReturnValues().Build();
	ASSERT_EQ(extra_result_op.GetResultSize(), 2);
	ASSERT_FALSE(extra_result_op.Verify());
}

TEST(SymbolOperationType, InferReturnTypesTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();
	const Type& symbol_type = dialect.GetType<HighLevelDialectType::SymbolType>();
	const InferReturnTypeOperationTypeInterface& infer_interface = dialect.GetOperationType<HighLevelDialectOperationType::SymbolOperationType>().GetInterface<InferReturnTypeOperationTypeInterface>();

	StringValue string_value(SGE_STR("symbol"));

	auto empty_result = infer_interface.InferReturnTypes(Vector<const Value*>());
	ASSERT_TRUE(empty_result.HasValue());
	ASSERT_EQ(empty_result.Get().GetSize(), 1);
	ASSERT_EQ(empty_result.Get()[0], &symbol_type);

	auto result = infer_interface.InferReturnTypes(Vector<const Value*>({&string_value}));
	ASSERT_TRUE(result.HasValue());
	ASSERT_EQ(result.Get().GetSize(), 1);
	ASSERT_EQ(result.Get()[0], &symbol_type);
}

TEST(SymbolOperationType, VerifyArgumentsTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();
	const OperationType& symbol_operation_type = dialect.GetOperationType<HighLevelDialectOperationType::SymbolOperationType>();

	StringValue string_value1(SGE_STR("symbol"));
	StringValue string_value2(SGE_STR("other"));
	StringValue empty_string_value(SGE_STR(""));
	IntegerValue integer_value(1);
	BooleanValue boolean_value(true);

	ASSERT_TRUE(symbol_operation_type.VerifyArguments(Vector<const Value*>({&string_value1})));
	ASSERT_TRUE(symbol_operation_type.VerifyArguments(Vector<const Value*>({&string_value2})));
	ASSERT_FALSE(symbol_operation_type.VerifyArguments(Vector<const Value*>()));
	ASSERT_FALSE(symbol_operation_type.VerifyArguments(Vector<const Value*>({&empty_string_value})));
	ASSERT_FALSE(symbol_operation_type.VerifyArguments(Vector<const Value*>({&integer_value})));
	ASSERT_FALSE(symbol_operation_type.VerifyArguments(Vector<const Value*>({&boolean_value})));
	ASSERT_FALSE(symbol_operation_type.VerifyArguments(Vector<const Value*>({&string_value1, &string_value2})));
}

TEST(SymbolOperationType, VerifyResultsTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();
	const OperationType& symbol_operation_type = dialect.GetOperationType<HighLevelDialectOperationType::SymbolOperationType>();
	const Type& tuple_type = dialect.GetType<HighLevelDialectType::TupleType>();
	const Type& symbol_type = dialect.GetType<HighLevelDialectType::SymbolType>();

	ResultValue symbol_result1(symbol_type);
	ResultValue symbol_result2(symbol_type);
	ResultValue tuple_result(tuple_type);

	ASSERT_TRUE(symbol_operation_type.VerifyResults(Vector<const ResultValue*>({&symbol_result1})));
	ASSERT_FALSE(symbol_operation_type.VerifyResults(Vector<const ResultValue*>()));
	ASSERT_FALSE(symbol_operation_type.VerifyResults(Vector<const ResultValue*>({&tuple_result})));
	ASSERT_FALSE(symbol_operation_type.VerifyResults(Vector<const ResultValue*>({&symbol_result1, &symbol_result2})));
	ASSERT_FALSE(symbol_operation_type.VerifyResults(Vector<const ResultValue*>({&symbol_result1, &tuple_result})));
}

TEST(SymbolOperationType, BuildOperationTest)
{
	Context context;
	HighLevelDialect& dialect = context.AddDialect<HighLevelDialect>();
	OperationType& symbol_operation_type = dialect.GetOperationType<HighLevelDialectOperationType::SymbolOperationType>();
	const Type& tuple_type = dialect.GetType<HighLevelDialectType::TupleType>();
	const Type& symbol_type = dialect.GetType<HighLevelDialectType::SymbolType>();

	Operation op = OperationBuilder(symbol_operation_type).AddArgument<StringValue>(SGE_STR("symbol")).InferReturnValues().Build();
	ASSERT_EQ(&op.GetOperationType(), &symbol_operation_type);
	ASSERT_EQ(op.GetArgumentSize(), 1);
	ASSERT_EQ(DynamicCast<const StringValue>(op.GetArgument(0))->GetValue(), SGE_STR("symbol"));
	ASSERT_EQ(op.GetResultSize(), 1);
	ASSERT_EQ(&op.GetResult(0).GetType(), &symbol_type);
	ASSERT_EQ(op.GetResult(0).GetBelongedOperation(), &op);
	ASSERT_TRUE(op.Verify());

	Operation no_argument_op = OperationBuilder(symbol_operation_type).InferReturnValues().Build();
	ASSERT_EQ(no_argument_op.GetResultSize(), 1);
	ASSERT_FALSE(no_argument_op.Verify());

	Operation empty_name_op = OperationBuilder(symbol_operation_type).AddArgument<StringValue>(SGE_STR("")).InferReturnValues().Build();
	ASSERT_FALSE(empty_name_op.Verify());

	Operation wrong_argument_op = OperationBuilder(symbol_operation_type).AddArgument<IntegerValue>(1).InferReturnValues().Build();
	ASSERT_FALSE(wrong_argument_op.Verify());

	Operation no_result_op = OperationBuilder(symbol_operation_type).AddArgument<StringValue>(SGE_STR("symbol")).Build();
	ASSERT_EQ(no_result_op.GetResultSize(), 0);
	ASSERT_FALSE(no_result_op.Verify());

	Operation wrong_result_op = OperationBuilder(symbol_operation_type).AddArgument<StringValue>(SGE_STR("symbol")).AddResult(tuple_type).Build();
	ASSERT_FALSE(wrong_result_op.Verify());
}