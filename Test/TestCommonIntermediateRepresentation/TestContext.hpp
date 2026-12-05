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
#include "Context.h"
#include "gtest/gtest.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;

class Dialect1ForTestContext : public Dialect, public DynamicCastHelperForDerived<Dialect1ForTestContext, Dialect>
{
public:
	inline static SizeType sm_DestructionCount = 0;

	inline Dialect1ForTestContext(Context& context)
		: Dialect(SGE_STR("Dialect1ForTestContext"), context)
	{
	}

	inline ~Dialect1ForTestContext() override
	{
		sm_DestructionCount += 1;
	}

	using DynamicCastHelperForDerived<Dialect1ForTestContext, Dialect>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, Dialect1ForTestContext);
SGE_DEFINE_TYPE_ID(, Dialect1ForTestContext);

class Dialect2ForTestContext : public Dialect, public DynamicCastHelperForDerived<Dialect2ForTestContext, Dialect>
{
public:
	inline static SizeType sm_DestructionCount = 0;

	inline Dialect2ForTestContext(Context& context)
		: Dialect(SGE_STR("Dialect2ForTestContext"), context)
	{
	}

	inline ~Dialect2ForTestContext() override
	{
		sm_DestructionCount += 1;
	}

	using DynamicCastHelperForDerived<Dialect2ForTestContext, Dialect>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, Dialect2ForTestContext);
SGE_DEFINE_TYPE_ID(, Dialect2ForTestContext);

TEST(Context, InstanceTest)
{
	Context context;
	const Context& ccontext = context;

	ASSERT_FALSE(context.HasDialect<Dialect1ForTestContext>());
	ASSERT_FALSE(context.HasDialectByName(SGE_STR("Dialect1ForTestContext")));
	ASSERT_EQ(context.QueryDialect<Dialect1ForTestContext>(), nullptr);
	ASSERT_EQ(ccontext.QueryDialect<Dialect1ForTestContext>(), nullptr);
	ASSERT_EQ(context.QueryDialectByName(SGE_STR("Dialect1ForTestContext")), nullptr);
	ASSERT_EQ(ccontext.QueryDialectByName(SGE_STR("Dialect1ForTestContext")), nullptr);
}

TEST(Context, AddDialectTest)
{
	Context context;

	Dialect1ForTestContext& dialect1 = context.AddDialect<Dialect1ForTestContext>();
	ASSERT_EQ(dialect1.GetName(), SGE_STR("Dialect1ForTestContext"));
	ASSERT_EQ(&dialect1.GetBelongedContext(), &context);
	ASSERT_TRUE(context.HasDialect<Dialect1ForTestContext>());
	ASSERT_TRUE(context.HasDialectByName(SGE_STR("Dialect1ForTestContext")));
	ASSERT_FALSE(context.HasDialect<Dialect2ForTestContext>());
	ASSERT_FALSE(context.HasDialectByName(SGE_STR("Dialect2ForTestContext")));

	Dialect2ForTestContext& dialect2 = context.AddDialect<Dialect2ForTestContext>();
	ASSERT_EQ(dialect2.GetName(), SGE_STR("Dialect2ForTestContext"));
	ASSERT_EQ(&dialect2.GetBelongedContext(), &context);
	ASSERT_NE(static_cast<Dialect*>(&dialect1), static_cast<Dialect*>(&dialect2));
	ASSERT_TRUE(context.HasDialect<Dialect1ForTestContext>());
	ASSERT_TRUE(context.HasDialect<Dialect2ForTestContext>());
	ASSERT_TRUE(context.HasDialectByName(SGE_STR("Dialect2ForTestContext")));
}

TEST(Context, GetDialectTest)
{
	Context context;
	Dialect1ForTestContext& dialect1 = context.AddDialect<Dialect1ForTestContext>();
	Dialect2ForTestContext& dialect2 = context.AddDialect<Dialect2ForTestContext>();
	const Context& ccontext = context;

	ASSERT_EQ(&context.GetDialect<Dialect1ForTestContext>(), &dialect1);
	ASSERT_EQ(&context.GetDialect<Dialect2ForTestContext>(), &dialect2);
	ASSERT_EQ(&ccontext.GetDialect<Dialect1ForTestContext>(), &dialect1);
	ASSERT_EQ(&ccontext.GetDialect<Dialect2ForTestContext>(), &dialect2);
}

TEST(Context, QueryDialectTest)
{
	Context context;
	const Context& ccontext = context;
	Dialect1ForTestContext& dialect1 = context.AddDialect<Dialect1ForTestContext>();

	ASSERT_EQ(context.QueryDialect<Dialect1ForTestContext>(), &dialect1);
	ASSERT_EQ(ccontext.QueryDialect<Dialect1ForTestContext>(), &dialect1);
	ASSERT_EQ(context.QueryDialect<Dialect2ForTestContext>(), nullptr);
	ASSERT_EQ(ccontext.QueryDialect<Dialect2ForTestContext>(), nullptr);

	Dialect2ForTestContext& dialect2 = context.AddDialect<Dialect2ForTestContext>();

	ASSERT_EQ(context.QueryDialect<Dialect2ForTestContext>(), &dialect2);
	ASSERT_EQ(ccontext.QueryDialect<Dialect2ForTestContext>(), &dialect2);
}

TEST(Context, GetDialectByNameTest)
{
	Context context;
	Dialect1ForTestContext& dialect1 = context.AddDialect<Dialect1ForTestContext>();
	Dialect2ForTestContext& dialect2 = context.AddDialect<Dialect2ForTestContext>();
	const Context& ccontext = context;

	Dialect& got1 = context.GetDialectByName(SGE_STR("Dialect1ForTestContext"));
	ASSERT_EQ(&got1, static_cast<Dialect*>(&dialect1));
	ASSERT_TRUE(Dialect1ForTestContext::IsInstance(got1));
	ASSERT_EQ(&context.GetDialectByName(SGE_STR("Dialect2ForTestContext")), static_cast<Dialect*>(&dialect2));

	const Dialect& cgot2 = ccontext.GetDialectByName(SGE_STR("Dialect2ForTestContext"));
	ASSERT_EQ(&cgot2, static_cast<const Dialect*>(&dialect2));
	ASSERT_TRUE(Dialect2ForTestContext::IsInstance(cgot2));
}

TEST(Context, QueryDialectByNameTest)
{
	Context context;
	const Context& ccontext = context;
	Dialect1ForTestContext& dialect1 = context.AddDialect<Dialect1ForTestContext>();

	ASSERT_EQ(context.QueryDialectByName(SGE_STR("Dialect1ForTestContext")), static_cast<Dialect*>(&dialect1));
	ASSERT_EQ(ccontext.QueryDialectByName(SGE_STR("Dialect1ForTestContext")), static_cast<const Dialect*>(&dialect1));
	ASSERT_EQ(context.QueryDialectByName(SGE_STR("Dialect2ForTestContext")), nullptr);
	ASSERT_EQ(ccontext.QueryDialectByName(SGE_STR("Dialect2ForTestContext")), nullptr);
	ASSERT_EQ(context.QueryDialectByName(SGE_STR("")), nullptr);
}

TEST(Context, IndependentContextsTest)
{
	Context context1;
	Context context2;
	Dialect1ForTestContext& dialect1_in_context1 = context1.AddDialect<Dialect1ForTestContext>();

	ASSERT_TRUE(context1.HasDialect<Dialect1ForTestContext>());
	ASSERT_FALSE(context2.HasDialect<Dialect1ForTestContext>());
	ASSERT_FALSE(context2.HasDialectByName(SGE_STR("Dialect1ForTestContext")));

	Dialect1ForTestContext& dialect1_in_context2 = context2.AddDialect<Dialect1ForTestContext>();

	ASSERT_NE(&dialect1_in_context1, &dialect1_in_context2);
	ASSERT_EQ(&dialect1_in_context1.GetBelongedContext(), &context1);
	ASSERT_EQ(&dialect1_in_context2.GetBelongedContext(), &context2);
	ASSERT_EQ(&context1.GetDialect<Dialect1ForTestContext>(), &dialect1_in_context1);
	ASSERT_EQ(&context2.GetDialect<Dialect1ForTestContext>(), &dialect1_in_context2);
}

TEST(Context, DestructionTest)
{
	SizeType dialect1_destruction_count = Dialect1ForTestContext::sm_DestructionCount;
	SizeType dialect2_destruction_count = Dialect2ForTestContext::sm_DestructionCount;
	{
		Context context;
		context.AddDialect<Dialect1ForTestContext>();
		context.AddDialect<Dialect2ForTestContext>();
		ASSERT_EQ(Dialect1ForTestContext::sm_DestructionCount, dialect1_destruction_count);
		ASSERT_EQ(Dialect2ForTestContext::sm_DestructionCount, dialect2_destruction_count);
	}
	ASSERT_EQ(Dialect1ForTestContext::sm_DestructionCount, dialect1_destruction_count + 1);
	ASSERT_EQ(Dialect2ForTestContext::sm_DestructionCount, dialect2_destruction_count + 1);
}