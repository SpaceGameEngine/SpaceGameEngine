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
#include "Dialect/BaseDialect.h"
#include "Context.h"
#include "gtest/gtest.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;
using namespace SpaceGameEngine::CommonIntermediateRepresentation::Dialects;

TEST(BaseDialect, ConstructionTest)
{
	Context context;
	BaseDialect& dialect = context.AddDialect<BaseDialect>();

	ASSERT_EQ(dialect.GetName(), SGE_STR("Base"));
	ASSERT_EQ(&dialect.GetBelongedContext(), &context);
	ASSERT_TRUE(context.HasDialectByName(SGE_STR("Base")));
	ASSERT_EQ(&context.GetDialectByName(SGE_STR("Base")), &dialect);
}

TEST(BaseDialect, TypesTest)
{
	Context context;
	BaseDialect& dialect = context.AddDialect<BaseDialect>();

	ASSERT_TRUE(dialect.HasType<BaseDialectType::VoidType>());
	ASSERT_TRUE(dialect.HasType<BaseDialectType::BooleanType>());
	ASSERT_TRUE(dialect.HasTypeByName(SGE_STR("Void")));
	ASSERT_TRUE(dialect.HasTypeByName(SGE_STR("Boolean")));
	ASSERT_FALSE(dialect.HasTypeByName(SGE_STR("None")));

	Type& void_type = dialect.GetType<BaseDialectType::VoidType>();
	Type& boolean_type = dialect.GetType<BaseDialectType::BooleanType>();

	ASSERT_EQ(void_type.GetName(), SGE_STR("Void"));
	ASSERT_EQ(boolean_type.GetName(), SGE_STR("Boolean"));
	ASSERT_EQ(&void_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&boolean_type.GetBelongedDialect(), &dialect);
	ASSERT_EQ(&dialect.GetTypeByName(SGE_STR("Void")), &void_type);
	ASSERT_EQ(&dialect.GetTypeByName(SGE_STR("Boolean")), &boolean_type);

	ASSERT_TRUE(BaseDialectType::VoidType::IsInstance(void_type));
	ASSERT_FALSE(BaseDialectType::VoidType::IsInstance(boolean_type));
	ASSERT_TRUE(BaseDialectType::BooleanType::IsInstance(boolean_type));
	ASSERT_FALSE(BaseDialectType::BooleanType::IsInstance(void_type));
	ASSERT_EQ(void_type.GetTypeId(), GetTypeId<BaseDialectType::VoidType>());
	ASSERT_EQ(boolean_type.GetTypeId(), GetTypeId<BaseDialectType::BooleanType>());
}

TEST(BaseDialect, DynamicCastTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<BaseDialect>();

	ASSERT_TRUE(BaseDialect::IsInstance(dialect));
	ASSERT_EQ(DynamicCast<BaseDialect>(dialect), &dialect);
	ASSERT_EQ(dialect.GetTypeId(), GetTypeId<BaseDialect>());
}