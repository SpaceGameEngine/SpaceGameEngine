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
#include "SpaceLanguageAPI.h"
#include "Dialect.h"
#include "Operation.h"

/*!
@ingroup SpaceLanguage
@{
*/

namespace SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage
{
	class SPACE_LANGUAGE_API HighLevelDialect : public CommonIntermediateRepresentation::Dialect, public DynamicCastHelperForDerived<HighLevelDialect, CommonIntermediateRepresentation::Dialect>
	{
	public:
		HighLevelDialect(CommonIntermediateRepresentation::Context& context);

		using DynamicCastHelperForDerived<HighLevelDialect, CommonIntermediateRepresentation::Dialect>::IsInstance;
	};

	namespace HighLevelDialectType
	{
		class SPACE_LANGUAGE_API TupleType : public CommonIntermediateRepresentation::Type, public DynamicCastHelperForDerived<TupleType, CommonIntermediateRepresentation::Type>
		{
		public:
			TupleType(CommonIntermediateRepresentation::Dialect& dialect);

			using DynamicCastHelperForDerived<TupleType, CommonIntermediateRepresentation::Type>::IsInstance;
		};

		class SPACE_LANGUAGE_API SymbolType : public CommonIntermediateRepresentation::Type, public DynamicCastHelperForDerived<SymbolType, CommonIntermediateRepresentation::Type>
		{
		public:
			SymbolType(CommonIntermediateRepresentation::Dialect& dialect);

			using DynamicCastHelperForDerived<SymbolType, CommonIntermediateRepresentation::Type>::IsInstance;
		};
	}

	namespace HighLevelDialectOperationType
	{
		class SPACE_LANGUAGE_API TupleOperationType : public CommonIntermediateRepresentation::OperationType,
													  public DynamicCastHelperForDerived<TupleOperationType, CommonIntermediateRepresentation::OperationType>,
													  public CommonIntermediateRepresentation::Interfaces<TupleOperationType, CommonIntermediateRepresentation::InferReturnTypeOperationTypeInterface>
		{
		public:
			TupleOperationType(CommonIntermediateRepresentation::Dialect& dialect);

			/*!
			@brief All arguments should be the LiteralValue or ReferenceValue whose result type is the TupleType or SymbolType.
			*/
			virtual bool VerifyArguments(const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const override;
			virtual bool VerifyResults(const Vector<const CommonIntermediateRepresentation::ResultValue*>& results, const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const override;

			virtual Optional<Vector<const CommonIntermediateRepresentation::Type*>> InferReturnTypes(const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const override;

			using DynamicCastHelperForDerived<TupleOperationType, CommonIntermediateRepresentation::OperationType>::IsInstance;
		};

		class SPACE_LANGUAGE_API SymbolOperationType : public CommonIntermediateRepresentation::OperationType,
													   public DynamicCastHelperForDerived<SymbolOperationType, CommonIntermediateRepresentation::OperationType>,
													   public CommonIntermediateRepresentation::Interfaces<SymbolOperationType, CommonIntermediateRepresentation::InferReturnTypeOperationTypeInterface>
		{
		public:
			SymbolOperationType(CommonIntermediateRepresentation::Dialect& dialect);

			virtual bool VerifyArguments(const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const override;
			virtual bool VerifyResults(const Vector<const CommonIntermediateRepresentation::ResultValue*>& results, const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const override;

			virtual Optional<Vector<const CommonIntermediateRepresentation::Type*>> InferReturnTypes(const Vector<const CommonIntermediateRepresentation::Value*>& arguments) const override;

			using DynamicCastHelperForDerived<SymbolOperationType, CommonIntermediateRepresentation::OperationType>::IsInstance;
		};
	}
}

SGE_DECLARE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialect);
SGE_DECLARE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialectType::TupleType);
SGE_DECLARE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialectType::SymbolType);
SGE_DECLARE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialectOperationType::TupleOperationType);
SGE_DECLARE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialectOperationType::SymbolOperationType);

/*!
@}
*/