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
#include "SpaceMetaLanguage/HighLevelDialect.h"
#include "Value.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage;

SpaceLanguage::SpaceMetaLanguage::HighLevelDialect::HighLevelDialect(CommonIntermediateRepresentation::Context& context)
	: CommonIntermediateRepresentation::Dialect(SGE_STR("SpaceMetaLanguageHighLevel"), context)
{
	AddType<HighLevelDialectType::TupleType>();
	AddType<HighLevelDialectType::SymbolType>();
	AddOperationType<HighLevelDialectOperationType::TupleOperationType>();
	AddOperationType<HighLevelDialectOperationType::SymbolOperationType>();
}

SGE_DEFINE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialect);

HighLevelDialectType::TupleType::TupleType(CommonIntermediateRepresentation::Dialect& dialect)
	: CommonIntermediateRepresentation::Type(SGE_STR("Tuple"), dialect)
{
}

SGE_DEFINE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialectType::TupleType);

HighLevelDialectType::SymbolType::SymbolType(CommonIntermediateRepresentation::Dialect& dialect)
	: CommonIntermediateRepresentation::Type(SGE_STR("Symbol"), dialect)
{
}

SGE_DEFINE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialectType::SymbolType);

HighLevelDialectOperationType::TupleOperationType::TupleOperationType(CommonIntermediateRepresentation::Dialect& dialect)
	: CommonIntermediateRepresentation::OperationType(SGE_STR("Tuple"), dialect)
{
}

bool HighLevelDialectOperationType::TupleOperationType::VerifyArguments(const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const
{
	for (auto iter = arguments.GetConstBegin(); iter != arguments.GetConstEnd(); ++iter)
	{
		const auto& argument = **iter;
		if (IsLiteralValue(argument))
			continue;
		const auto preference_value = DynamicCast<CommonIntermediateRepresentation::ReferenceValue>(argument);
		if (!preference_value)
			return false;
		const auto& argument_type = preference_value->GetResultValue().GetType();
		if ((!HighLevelDialectType::TupleType::IsInstance(argument_type)) && (!HighLevelDialectType::SymbolType::IsInstance(argument_type)))
			return false;
	}
	return true;
}

bool HighLevelDialectOperationType::TupleOperationType::VerifyResults(const Vector<const CommonIntermediateRepresentation::ResultValue*>& results, const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const
{
	return results.GetSize() == 1 && HighLevelDialectType::TupleType::IsInstance(results[0]->GetType());
}

SpaceGameEngine::Optional<SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> HighLevelDialectOperationType::TupleOperationType::InferReturnTypes(const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const
{
	return Vector<const CommonIntermediateRepresentation::Type*>({&GetBelongedDialect().GetType<HighLevelDialectType::TupleType>()});
}

SGE_DEFINE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialectOperationType::TupleOperationType);

HighLevelDialectOperationType::SymbolOperationType::SymbolOperationType(CommonIntermediateRepresentation::Dialect& dialect)
	: CommonIntermediateRepresentation::OperationType(SGE_STR("Symbol"), dialect)
{
}

bool HighLevelDialectOperationType::SymbolOperationType::VerifyArguments(const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const
{
	if (arguments.GetSize() != 1)
		return false;
	auto symbol_name = DynamicCast<CommonIntermediateRepresentation::StringValue>(*arguments[0]);
	if (!symbol_name)
		return false;
	if (!symbol_name->GetValue().GetSize())
		return false;
	return true;
}

bool HighLevelDialectOperationType::SymbolOperationType::VerifyResults(const Vector<const CommonIntermediateRepresentation::ResultValue*>& results, const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const
{
	return results.GetSize() == 1 && HighLevelDialectType::SymbolType::IsInstance(results[0]->GetType());
}

SpaceGameEngine::Optional<SpaceGameEngine::Vector<const SpaceGameEngine::CommonIntermediateRepresentation::Type*>> HighLevelDialectOperationType::SymbolOperationType::InferReturnTypes(const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const
{
	return Vector<const CommonIntermediateRepresentation::Type*>({&GetBelongedDialect().GetType<HighLevelDialectType::SymbolType>()});
}

SGE_DEFINE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialectOperationType::SymbolOperationType);
