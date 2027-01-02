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
#include "Value.h"

/*!
@ingroup CommonIntermediateRepresentation
@{
*/

namespace SpaceGameEngine::CommonIntermediateRepresentation::Dialects
{
	class COMMON_INTERMEDIATE_REPRESENTATION_API FunctionDialect : public Dialect, public DynamicCastHelperForDerived<FunctionDialect, Dialect>
	{
	public:
		FunctionDialect(Context& context);

		using DynamicCastHelperForDerived<FunctionDialect, Dialect>::IsInstance;
	};

	struct OperationTypeNotFunctionDefineOperationTypeError
	{
		inline static const ErrorMessageChar pContent[] = SGE_ESTR("The operation type is not FunctionDefineOperationType.");
		static COMMON_INTERMEDIATE_REPRESENTATION_API bool Judge(const OperationType& operation_type);
	};

	namespace FunctionDialectType
	{
		class COMMON_INTERMEDIATE_REPRESENTATION_API FunctionType : public Type, public DynamicCastHelperForDerived<FunctionType, Type>
		{
		public:
			static String GetTypeName(const Vector<const Type*>& parameter_types, const Vector<const Type*>& return_types);
			static const FunctionType& GetOrAddTypeFromFunctionDefineOperation(Dialect& dialect, const Operation& operation);

			FunctionType(Dialect& dialect, const Vector<const Type*>& parameter_types, const Vector<const Type*>& return_types);

			const Vector<const Type*>& GetParameterTypes() const;
			const Vector<const Type*>& GetReturnTypes() const;

			using DynamicCastHelperForDerived<FunctionType, Type>::IsInstance;

		private:
			const Vector<const Type*> m_ParameterTypes;
			const Vector<const Type*> m_ReturnTypes;
		};
	}

	namespace FunctionDialectOperationType
	{
		/*!
		@brief The operation type for defining a function. Its result's type is the FunctionType and it need to be defined manually.
		*/
		class COMMON_INTERMEDIATE_REPRESENTATION_API DefineOperationType : public OperationType,
																		   public DynamicCastHelperForDerived<DefineOperationType, OperationType>,
																		   public Interfaces<DefineOperationType, InferReturnTypeOperationTypeInterface>
		{
		public:
			DefineOperationType(Dialect& dialect);

			virtual bool VerifyArguments(const Vector<const Value*>& arguments) const override;
			virtual bool VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const override;

			virtual Optional<Vector<const Type*>> InferReturnTypes(const Vector<const Value*>& arguments) const override;

			using DynamicCastHelperForDerived<DefineOperationType, OperationType>::IsInstance;
		};

		class COMMON_INTERMEDIATE_REPRESENTATION_API CallOperationType : public OperationType,
																		 public DynamicCastHelperForDerived<CallOperationType, OperationType>,
																		 public Interfaces<CallOperationType, InferReturnTypeOperationTypeInterface>
		{
		public:
			CallOperationType(Dialect& dialect);

			virtual bool VerifyArguments(const Vector<const Value*>& arguments) const override;
			virtual bool VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const override;

			virtual Optional<Vector<const Type*>> InferReturnTypes(const Vector<const Value*>& arguments) const override;

			using DynamicCastHelperForDerived<CallOperationType, OperationType>::IsInstance;
		};

		class COMMON_INTERMEDIATE_REPRESENTATION_API ParameterOperationType : public OperationType,
																			  public DynamicCastHelperForDerived<ParameterOperationType, OperationType>,
																			  public Interfaces<ParameterOperationType, InferReturnTypeOperationTypeInterface>
		{
		public:
			ParameterOperationType(Dialect& dialect);

			virtual bool VerifyArguments(const Vector<const Value*>& arguments) const override;
			virtual bool VerifyResults(const Vector<const ResultValue*>& results, const Vector<const Value*>& arguments) const override;

			virtual Optional<Vector<const Type*>> InferReturnTypes(const Vector<const Value*>& arguments) const override;

			using DynamicCastHelperForDerived<ParameterOperationType, OperationType>::IsInstance;
		};

		class COMMON_INTERMEDIATE_REPRESENTATION_API ReturnOperationType : public OperationType, public DynamicCastHelperForDerived<ReturnOperationType, OperationType>
		{
		public:
			ReturnOperationType(Dialect& dialect);

			/*!
			@brief All arguments should be the ReferenceValue.
			*/
			virtual bool VerifyArguments(const Vector<const Value*>& arguments) const override;

			using DynamicCastHelperForDerived<ReturnOperationType, OperationType>::IsInstance;
		};

		namespace Detail
		{
			COMMON_INTERMEDIATE_REPRESENTATION_API Vector<const Type*> GetParameterTypesFromBlock(const BlockValue& block);
			/*!
			@brief Get the types of values from given list value. The list must be a list of type values, or the result will be an empty optional.
			*/
			COMMON_INTERMEDIATE_REPRESENTATION_API Optional<Vector<const Type*>> GetReturnValueTypesFromList(const ListValue& list);
			/*!
			@brief Get the types of values returned from a block and its children runnable blocks. If the blocks have no return operation, return an empty vector. The valid blocks should not have multiple return operations with different types, in that case, the result will be an empty optional.
			@return Types, Has return operation or not.
			*/
			COMMON_INTERMEDIATE_REPRESENTATION_API Optional<Pair<Vector<const Type*>, bool>> GetReturnValueTypesFromBlock(const BlockValue& block);
			/*!
			@brief Get the types of values from given list value. The list must be a list of reference values, or the result will be an empty optional.
			*/
			COMMON_INTERMEDIATE_REPRESENTATION_API Optional<Vector<const Type*>> GetArgumentTypesFromList(const ListValue& list);
			COMMON_INTERMEDIATE_REPRESENTATION_API Vector<const Type*> GetTypesFromResult(const Vector<const ResultValue*>& results);
		}
	}
}

SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialect);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectType::FunctionType);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectOperationType::DefineOperationType);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectOperationType::CallOperationType);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectOperationType::ParameterOperationType);
SGE_DECLARE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::FunctionDialectOperationType::ReturnOperationType);
/*!
@}
*/