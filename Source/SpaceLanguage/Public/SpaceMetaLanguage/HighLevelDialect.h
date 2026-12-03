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
		friend class CommonIntermediateRepresentation::Context;

		using DynamicCastHelperForDerived<HighLevelDialect, CommonIntermediateRepresentation::Dialect>::IsInstance;

	private:
		HighLevelDialect(CommonIntermediateRepresentation::Context& context);
	};
}

SGE_DECLARE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialect);

/*!
@}
*/