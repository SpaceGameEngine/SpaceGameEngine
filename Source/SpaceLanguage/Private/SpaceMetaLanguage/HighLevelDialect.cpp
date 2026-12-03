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

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage;

SpaceLanguage::SpaceMetaLanguage::HighLevelDialect::HighLevelDialect(CommonIntermediateRepresentation::Context& context)
	: CommonIntermediateRepresentation::Dialect(SGE_STR("SpaceMetaLanguageHighLevelDialect"), context)
{
}

SGE_DEFINE_TYPE_ID(SPACE_LANGUAGE_API, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::HighLevelDialect);
