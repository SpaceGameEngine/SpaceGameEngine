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
#include "Dialect/BaseDialect.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;
using namespace SpaceGameEngine::CommonIntermediateRepresentation::Dialects;

BaseDialect::BaseDialect(Context& context)
	: Dialect(SGE_STR("Base"), context)
{
	AddType<BaseDialectType::VoidType>();
	AddType<BaseDialectType::BooleanType>();
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::BaseDialect);

BaseDialectType::VoidType::VoidType(Dialect& dialect)
	: Type(SGE_STR("Void"), dialect)
{
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::BaseDialectType::VoidType);

BaseDialectType::BooleanType::BooleanType(Dialect& dialect)
	: Type(SGE_STR("Boolean"), dialect)
{
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Dialects::BaseDialectType::BooleanType);
