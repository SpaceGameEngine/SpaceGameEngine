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
#include "Context.h"
#include "gtest/gtest.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;

class OperationType1ForTestDialect : public OperationType, public DynamicCastHelperForDerived<OperationType1ForTestDialect, OperationType>
{
public:
	inline static SizeType sm_DestructionCount = 0;

	inline OperationType1ForTestDialect(Dialect& dialect)
		: OperationType(SGE_STR("OperationType1ForTestDialect"), dialect)
	{
	}

	inline ~OperationType1ForTestDialect() override
	{
		sm_DestructionCount += 1;
	}

	using DynamicCastHelperForDerived<OperationType1ForTestDialect, OperationType>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, OperationType1ForTestDialect);
SGE_DEFINE_TYPE_ID(, OperationType1ForTestDialect);

class OperationType2ForTestDialect : public OperationType, public DynamicCastHelperForDerived<OperationType2ForTestDialect, OperationType>
{
public:
	inline OperationType2ForTestDialect(Dialect& dialect)
		: OperationType(SGE_STR("OperationType2ForTestDialect"), dialect)
	{
	}

	using DynamicCastHelperForDerived<OperationType2ForTestDialect, OperationType>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, OperationType2ForTestDialect);
SGE_DEFINE_TYPE_ID(, OperationType2ForTestDialect);

class Type1ForTestDialect : public Type, public DynamicCastHelperForDerived<Type1ForTestDialect, Type>
{
public:
	inline static SizeType sm_DestructionCount = 0;

	inline Type1ForTestDialect(Dialect& dialect)
		: Type(SGE_STR("Type1ForTestDialect"), dialect)
	{
	}

	inline ~Type1ForTestDialect() override
	{
		sm_DestructionCount += 1;
	}

	using DynamicCastHelperForDerived<Type1ForTestDialect, Type>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, Type1ForTestDialect);
SGE_DEFINE_TYPE_ID(, Type1ForTestDialect);

class Type2ForTestDialect : public Type, public DynamicCastHelperForDerived<Type2ForTestDialect, Type>
{
public:
	inline Type2ForTestDialect(Dialect& dialect)
		: Type(SGE_STR("Type2ForTestDialect"), dialect)
	{
	}

	using DynamicCastHelperForDerived<Type2ForTestDialect, Type>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, Type2ForTestDialect);
SGE_DEFINE_TYPE_ID(, Type2ForTestDialect);

// its name and value are given by constructor arguments, used to check the argument forwarding of AddType and AddTypeIfNotExists
class ParameterizedTypeForTestDialect : public Type, public DynamicCastHelperForDerived<ParameterizedTypeForTestDialect, Type>
{
public:
	inline static SizeType sm_DestructionCount = 0;

	inline ParameterizedTypeForTestDialect(Dialect& dialect, const String& name, SizeType value)
		: Type(name, dialect), m_Value(value)
	{
	}

	inline ~ParameterizedTypeForTestDialect() override
	{
		sm_DestructionCount += 1;
	}

	inline SizeType GetValue() const
	{
		return m_Value;
	}

	using DynamicCastHelperForDerived<ParameterizedTypeForTestDialect, Type>::IsInstance;

private:
	SizeType m_Value;
};

SGE_DECLARE_TYPE_ID(, ParameterizedTypeForTestDialect);
SGE_DEFINE_TYPE_ID(, ParameterizedTypeForTestDialect);

// shares its name with Type1ForTestDialect, used to check that operation types and types live in separate namespaces
class OperationTypeWithTypeNameForTestDialect : public OperationType, public DynamicCastHelperForDerived<OperationTypeWithTypeNameForTestDialect, OperationType>
{
public:
	inline OperationTypeWithTypeNameForTestDialect(Dialect& dialect)
		: OperationType(SGE_STR("Type1ForTestDialect"), dialect)
	{
	}

	using DynamicCastHelperForDerived<OperationTypeWithTypeNameForTestDialect, OperationType>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, OperationTypeWithTypeNameForTestDialect);
SGE_DEFINE_TYPE_ID(, OperationTypeWithTypeNameForTestDialect);

class Dialect1ForTestDialect : public Dialect, public DynamicCastHelperForDerived<Dialect1ForTestDialect, Dialect>
{
public:
	inline Dialect1ForTestDialect(Context& context)
		: Dialect(SGE_STR("Dialect1ForTestDialect"), context)
	{
	}

	using DynamicCastHelperForDerived<Dialect1ForTestDialect, Dialect>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, Dialect1ForTestDialect);
SGE_DEFINE_TYPE_ID(, Dialect1ForTestDialect);

class Dialect2ForTestDialect : public Dialect, public DynamicCastHelperForDerived<Dialect2ForTestDialect, Dialect>
{
public:
	inline Dialect2ForTestDialect(Context& context)
		: Dialect(SGE_STR("Dialect2ForTestDialect"), context)
	{
	}

	using DynamicCastHelperForDerived<Dialect2ForTestDialect, Dialect>::IsInstance;
};

SGE_DECLARE_TYPE_ID(, Dialect2ForTestDialect);
SGE_DEFINE_TYPE_ID(, Dialect2ForTestDialect);

TEST(Dialect, GetNameTest)
{
	Context context;
	Dialect1ForTestDialect& dialect1 = context.AddDialect<Dialect1ForTestDialect>();
	Dialect2ForTestDialect& dialect2 = context.AddDialect<Dialect2ForTestDialect>();
	const Dialect& cdialect1 = dialect1;

	ASSERT_EQ(dialect1.GetName(), SGE_STR("Dialect1ForTestDialect"));
	ASSERT_EQ(dialect2.GetName(), SGE_STR("Dialect2ForTestDialect"));
	ASSERT_EQ(cdialect1.GetName(), SGE_STR("Dialect1ForTestDialect"));
}

TEST(Dialect, GetBelongedContextTest)
{
	Context context1;
	Context context2;
	Dialect& dialect1 = context1.AddDialect<Dialect1ForTestDialect>();
	Dialect& dialect2 = context2.AddDialect<Dialect1ForTestDialect>();
	const Dialect& cdialect1 = dialect1;

	ASSERT_EQ(&dialect1.GetBelongedContext(), &context1);
	ASSERT_EQ(&cdialect1.GetBelongedContext(), static_cast<const Context*>(&context1));
	ASSERT_EQ(&dialect2.GetBelongedContext(), &context2);
	ASSERT_NE(&dialect1, &dialect2);
}

TEST(Dialect, DynamicCastTest)
{
	Context context;
	Dialect& dialect1 = context.AddDialect<Dialect1ForTestDialect>();
	Dialect& dialect2 = context.AddDialect<Dialect2ForTestDialect>();

	ASSERT_TRUE(Dialect::IsInstance(dialect1));
	ASSERT_TRUE(Dialect1ForTestDialect::IsInstance(dialect1));
	ASSERT_FALSE(Dialect2ForTestDialect::IsInstance(dialect1));
	ASSERT_TRUE(Dialect2ForTestDialect::IsInstance(dialect2));
	ASSERT_FALSE(Dialect1ForTestDialect::IsInstance(dialect2));

	ASSERT_EQ(dialect1.GetTypeId(), GetTypeId<Dialect1ForTestDialect>());
	ASSERT_EQ(dialect2.GetTypeId(), GetTypeId<Dialect2ForTestDialect>());

	ASSERT_EQ(DynamicCast<Dialect1ForTestDialect>(dialect1), &dialect1);
	ASSERT_EQ(DynamicCast<Dialect2ForTestDialect>(dialect1), nullptr);

	const Dialect& cdialect2 = dialect2;
	ASSERT_EQ(DynamicCast<const Dialect2ForTestDialect>(cdialect2), &dialect2);
	ASSERT_EQ(DynamicCast<const Dialect1ForTestDialect>(cdialect2), nullptr);
}

TEST(Dialect, AddOperationTypeTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();

	ASSERT_FALSE(dialect.HasOperationType<OperationType1ForTestDialect>());
	ASSERT_FALSE(dialect.HasOperationTypeByName(SGE_STR("OperationType1ForTestDialect")));

	OperationType1ForTestDialect& operation_type1 = dialect.AddOperationType<OperationType1ForTestDialect>();
	ASSERT_EQ(operation_type1.GetName(), SGE_STR("OperationType1ForTestDialect"));
	ASSERT_EQ(&operation_type1.GetBelongedDialect(), &dialect);
	ASSERT_TRUE(dialect.HasOperationType<OperationType1ForTestDialect>());
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("OperationType1ForTestDialect")));
	ASSERT_FALSE(dialect.HasOperationType<OperationType2ForTestDialect>());
	ASSERT_FALSE(dialect.HasOperationTypeByName(SGE_STR("OperationType2ForTestDialect")));

	OperationType2ForTestDialect& operation_type2 = dialect.AddOperationType<OperationType2ForTestDialect>();
	ASSERT_NE(static_cast<OperationType*>(&operation_type1), static_cast<OperationType*>(&operation_type2));
	ASSERT_TRUE(dialect.HasOperationType<OperationType2ForTestDialect>());
	ASSERT_TRUE(dialect.HasOperationTypeByName(SGE_STR("OperationType2ForTestDialect")));

	// operation types are not types
	ASSERT_FALSE(dialect.HasType(SGE_STR("OperationType1ForTestDialect")));
	ASSERT_FALSE(dialect.HasType(SGE_STR("OperationType2ForTestDialect")));
}

TEST(Dialect, GetOperationTypeTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();
	OperationType1ForTestDialect& operation_type1 = dialect.AddOperationType<OperationType1ForTestDialect>();
	OperationType2ForTestDialect& operation_type2 = dialect.AddOperationType<OperationType2ForTestDialect>();
	const Dialect& cdialect = dialect;

	ASSERT_EQ(&dialect.GetOperationType<OperationType1ForTestDialect>(), &operation_type1);
	ASSERT_EQ(&dialect.GetOperationType<OperationType2ForTestDialect>(), &operation_type2);
	ASSERT_EQ(&cdialect.GetOperationType<OperationType1ForTestDialect>(), &operation_type1);
	ASSERT_EQ(&cdialect.GetOperationType<OperationType2ForTestDialect>(), &operation_type2);
}

TEST(Dialect, QueryOperationTypeTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();
	const Dialect& cdialect = dialect;

	ASSERT_EQ(dialect.QueryOperationType<OperationType1ForTestDialect>(), nullptr);
	ASSERT_EQ(cdialect.QueryOperationType<OperationType1ForTestDialect>(), nullptr);

	OperationType1ForTestDialect& operation_type1 = dialect.AddOperationType<OperationType1ForTestDialect>();

	ASSERT_EQ(dialect.QueryOperationType<OperationType1ForTestDialect>(), &operation_type1);
	ASSERT_EQ(cdialect.QueryOperationType<OperationType1ForTestDialect>(), &operation_type1);
	ASSERT_EQ(dialect.QueryOperationType<OperationType2ForTestDialect>(), nullptr);
	ASSERT_EQ(cdialect.QueryOperationType<OperationType2ForTestDialect>(), nullptr);
}

TEST(Dialect, GetOperationTypeByNameTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();
	OperationType1ForTestDialect& operation_type1 = dialect.AddOperationType<OperationType1ForTestDialect>();
	OperationType2ForTestDialect& operation_type2 = dialect.AddOperationType<OperationType2ForTestDialect>();
	const Dialect& cdialect = dialect;

	OperationType& got1 = dialect.GetOperationTypeByName(SGE_STR("OperationType1ForTestDialect"));
	ASSERT_EQ(&got1, static_cast<OperationType*>(&operation_type1));
	ASSERT_TRUE(OperationType1ForTestDialect::IsInstance(got1));
	ASSERT_EQ(&dialect.GetOperationTypeByName(SGE_STR("OperationType2ForTestDialect")), static_cast<OperationType*>(&operation_type2));

	const OperationType& cgot2 = cdialect.GetOperationTypeByName(SGE_STR("OperationType2ForTestDialect"));
	ASSERT_EQ(&cgot2, static_cast<const OperationType*>(&operation_type2));
	ASSERT_TRUE(OperationType2ForTestDialect::IsInstance(cgot2));
}

TEST(Dialect, QueryOperationTypeByNameTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();
	const Dialect& cdialect = dialect;

	ASSERT_EQ(dialect.QueryOperationTypeByName(SGE_STR("OperationType1ForTestDialect")), nullptr);
	ASSERT_EQ(cdialect.QueryOperationTypeByName(SGE_STR("OperationType1ForTestDialect")), nullptr);

	OperationType1ForTestDialect& operation_type1 = dialect.AddOperationType<OperationType1ForTestDialect>();

	ASSERT_EQ(dialect.QueryOperationTypeByName(SGE_STR("OperationType1ForTestDialect")), static_cast<OperationType*>(&operation_type1));
	ASSERT_EQ(cdialect.QueryOperationTypeByName(SGE_STR("OperationType1ForTestDialect")), static_cast<const OperationType*>(&operation_type1));
	ASSERT_EQ(dialect.QueryOperationTypeByName(SGE_STR("OperationType2ForTestDialect")), nullptr);
	ASSERT_EQ(cdialect.QueryOperationTypeByName(SGE_STR("OperationType2ForTestDialect")), nullptr);
	ASSERT_EQ(dialect.QueryOperationTypeByName(SGE_STR("")), nullptr);
}

TEST(Dialect, AddTypeTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();

	ASSERT_FALSE(dialect.HasType(SGE_STR("Type1ForTestDialect")));

	Type1ForTestDialect& type1 = dialect.AddType<Type1ForTestDialect>();
	ASSERT_EQ(type1.GetName(), SGE_STR("Type1ForTestDialect"));
	ASSERT_EQ(&type1.GetBelongedDialect(), &dialect);
	ASSERT_TRUE(dialect.HasType(SGE_STR("Type1ForTestDialect")));
	ASSERT_FALSE(dialect.HasType(SGE_STR("Type2ForTestDialect")));

	Type2ForTestDialect& type2 = dialect.AddType<Type2ForTestDialect>();
	ASSERT_NE(static_cast<Type*>(&type1), static_cast<Type*>(&type2));
	ASSERT_TRUE(dialect.HasType(SGE_STR("Type2ForTestDialect")));

	// types are not operation types
	ASSERT_FALSE(dialect.HasOperationTypeByName(SGE_STR("Type1ForTestDialect")));
	ASSERT_FALSE(dialect.HasOperationTypeByName(SGE_STR("Type2ForTestDialect")));
}

TEST(Dialect, AddTypeWithArgumentsTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();

	ParameterizedTypeForTestDialect& ptype1 = dialect.AddType<ParameterizedTypeForTestDialect>(SGE_STR("PType1"), 1);
	ASSERT_EQ(ptype1.GetName(), SGE_STR("PType1"));
	ASSERT_EQ(ptype1.GetValue(), 1);
	ASSERT_EQ(&ptype1.GetBelongedDialect(), &dialect);
	ASSERT_TRUE(dialect.HasType(SGE_STR("PType1")));
	ASSERT_FALSE(dialect.HasType(SGE_STR("PType2")));

	// the same C++ type can be added multiple times with different names
	ParameterizedTypeForTestDialect& ptype2 = dialect.AddType<ParameterizedTypeForTestDialect>(SGE_STR("PType2"), 2);
	ASSERT_NE(&ptype1, &ptype2);
	ASSERT_EQ(ptype2.GetName(), SGE_STR("PType2"));
	ASSERT_EQ(ptype2.GetValue(), 2);
	ASSERT_TRUE(dialect.HasType(SGE_STR("PType2")));
	ASSERT_EQ(&dialect.GetType(SGE_STR("PType1")), static_cast<Type*>(&ptype1));
	ASSERT_EQ(&dialect.GetType(SGE_STR("PType2")), static_cast<Type*>(&ptype2));
}

TEST(Dialect, AddTypeIfNotExistsTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();
	SizeType type1_destruction_count = Type1ForTestDialect::sm_DestructionCount;

	ASSERT_FALSE(dialect.HasType(SGE_STR("Type1ForTestDialect")));

	Type1ForTestDialect& type1 = dialect.AddTypeIfNotExists<Type1ForTestDialect>();
	ASSERT_EQ(type1.GetName(), SGE_STR("Type1ForTestDialect"));
	ASSERT_EQ(&type1.GetBelongedDialect(), &dialect);
	ASSERT_TRUE(dialect.HasType(SGE_STR("Type1ForTestDialect")));
	ASSERT_EQ(&dialect.GetType(SGE_STR("Type1ForTestDialect")), static_cast<Type*>(&type1));
	ASSERT_EQ(Type1ForTestDialect::sm_DestructionCount, type1_destruction_count);

	// returns the existing type and destroys the temporary one
	Type1ForTestDialect& type1_again = dialect.AddTypeIfNotExists<Type1ForTestDialect>();
	ASSERT_EQ(&type1_again, &type1);
	ASSERT_EQ(Type1ForTestDialect::sm_DestructionCount, type1_destruction_count + 1);
	ASSERT_EQ(&dialect.GetType(SGE_STR("Type1ForTestDialect")), static_cast<Type*>(&type1));

	// reuses the type added by AddType
	Type2ForTestDialect& type2 = dialect.AddType<Type2ForTestDialect>();
	ASSERT_EQ(&dialect.AddTypeIfNotExists<Type2ForTestDialect>(), &type2);

	// arguments are forwarded, and the existing type is matched by name
	SizeType ptype_destruction_count = ParameterizedTypeForTestDialect::sm_DestructionCount;
	ParameterizedTypeForTestDialect& ptype1 = dialect.AddTypeIfNotExists<ParameterizedTypeForTestDialect>(SGE_STR("PType1"), 1);
	ASSERT_EQ(ptype1.GetName(), SGE_STR("PType1"));
	ASSERT_EQ(ptype1.GetValue(), 1);
	ParameterizedTypeForTestDialect& ptype2 = dialect.AddTypeIfNotExists<ParameterizedTypeForTestDialect>(SGE_STR("PType2"), 2);
	ASSERT_NE(&ptype1, &ptype2);
	ASSERT_EQ(ptype2.GetValue(), 2);
	ASSERT_EQ(ParameterizedTypeForTestDialect::sm_DestructionCount, ptype_destruction_count);

	ParameterizedTypeForTestDialect& ptype1_again = dialect.AddTypeIfNotExists<ParameterizedTypeForTestDialect>(SGE_STR("PType1"), 3);
	ASSERT_EQ(&ptype1_again, &ptype1);
	ASSERT_EQ(ptype1_again.GetValue(), 1);
	ASSERT_EQ(ParameterizedTypeForTestDialect::sm_DestructionCount, ptype_destruction_count + 1);
}

TEST(Dialect, GetTypeTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();
	Type1ForTestDialect& type1 = dialect.AddType<Type1ForTestDialect>();
	Type2ForTestDialect& type2 = dialect.AddType<Type2ForTestDialect>();
	const Dialect& cdialect = dialect;

	Type& got1 = dialect.GetType(SGE_STR("Type1ForTestDialect"));
	ASSERT_EQ(&got1, static_cast<Type*>(&type1));
	ASSERT_TRUE(Type1ForTestDialect::IsInstance(got1));
	ASSERT_EQ(&dialect.GetType(SGE_STR("Type2ForTestDialect")), static_cast<Type*>(&type2));

	const Type& cgot2 = cdialect.GetType(SGE_STR("Type2ForTestDialect"));
	ASSERT_EQ(&cgot2, static_cast<const Type*>(&type2));
	ASSERT_TRUE(Type2ForTestDialect::IsInstance(cgot2));
}

TEST(Dialect, QueryTypeTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();
	const Dialect& cdialect = dialect;

	ASSERT_EQ(dialect.QueryType(SGE_STR("Type1ForTestDialect")), nullptr);
	ASSERT_EQ(cdialect.QueryType(SGE_STR("Type1ForTestDialect")), nullptr);

	Type1ForTestDialect& type1 = dialect.AddType<Type1ForTestDialect>();

	ASSERT_EQ(dialect.QueryType(SGE_STR("Type1ForTestDialect")), static_cast<Type*>(&type1));
	ASSERT_EQ(cdialect.QueryType(SGE_STR("Type1ForTestDialect")), static_cast<const Type*>(&type1));
	ASSERT_EQ(dialect.QueryType(SGE_STR("Type2ForTestDialect")), nullptr);
	ASSERT_EQ(cdialect.QueryType(SGE_STR("Type2ForTestDialect")), nullptr);
	ASSERT_EQ(dialect.QueryType(SGE_STR("")), nullptr);
}

TEST(Dialect, OperationTypeAndTypeNameIndependentTest)
{
	Context context;
	Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();
	Type1ForTestDialect& type1 = dialect.AddType<Type1ForTestDialect>();
	OperationTypeWithTypeNameForTestDialect& operation_type = dialect.AddOperationType<OperationTypeWithTypeNameForTestDialect>();

	ASSERT_EQ(type1.GetName(), operation_type.GetName());
	ASSERT_EQ(&dialect.GetType(SGE_STR("Type1ForTestDialect")), static_cast<Type*>(&type1));
	ASSERT_EQ(&dialect.GetOperationTypeByName(SGE_STR("Type1ForTestDialect")), static_cast<OperationType*>(&operation_type));
}

TEST(Dialect, SameTypeInDifferentDialectsTest)
{
	Context context;
	Dialect& dialect1 = context.AddDialect<Dialect1ForTestDialect>();
	Dialect& dialect2 = context.AddDialect<Dialect2ForTestDialect>();

	Type1ForTestDialect& type1_in_dialect1 = dialect1.AddType<Type1ForTestDialect>();
	Type1ForTestDialect& type1_in_dialect2 = dialect2.AddType<Type1ForTestDialect>();
	OperationType1ForTestDialect& operation_type1_in_dialect1 = dialect1.AddOperationType<OperationType1ForTestDialect>();
	OperationType1ForTestDialect& operation_type1_in_dialect2 = dialect2.AddOperationType<OperationType1ForTestDialect>();

	ASSERT_NE(&type1_in_dialect1, &type1_in_dialect2);
	ASSERT_EQ(&type1_in_dialect1.GetBelongedDialect(), &dialect1);
	ASSERT_EQ(&type1_in_dialect2.GetBelongedDialect(), &dialect2);
	ASSERT_EQ(&dialect1.GetType(SGE_STR("Type1ForTestDialect")), static_cast<Type*>(&type1_in_dialect1));
	ASSERT_EQ(&dialect2.GetType(SGE_STR("Type1ForTestDialect")), static_cast<Type*>(&type1_in_dialect2));

	ASSERT_NE(&operation_type1_in_dialect1, &operation_type1_in_dialect2);
	ASSERT_EQ(&operation_type1_in_dialect1.GetBelongedDialect(), &dialect1);
	ASSERT_EQ(&operation_type1_in_dialect2.GetBelongedDialect(), &dialect2);
	ASSERT_EQ(&dialect1.GetOperationType<OperationType1ForTestDialect>(), &operation_type1_in_dialect1);
	ASSERT_EQ(&dialect2.GetOperationType<OperationType1ForTestDialect>(), &operation_type1_in_dialect2);
}

TEST(Dialect, DestructionTest)
{
	SizeType operation_type_destruction_count = OperationType1ForTestDialect::sm_DestructionCount;
	SizeType type_destruction_count = Type1ForTestDialect::sm_DestructionCount;
	{
		Context context;
		Dialect& dialect = context.AddDialect<Dialect1ForTestDialect>();
		dialect.AddOperationType<OperationType1ForTestDialect>();
		dialect.AddType<Type1ForTestDialect>();
		ASSERT_EQ(OperationType1ForTestDialect::sm_DestructionCount, operation_type_destruction_count);
		ASSERT_EQ(Type1ForTestDialect::sm_DestructionCount, type_destruction_count);
	}
	ASSERT_EQ(OperationType1ForTestDialect::sm_DestructionCount, operation_type_destruction_count + 1);
	ASSERT_EQ(Type1ForTestDialect::sm_DestructionCount, type_destruction_count + 1);
}