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
#include "Lexer.h"
#include "TopDownParser.hpp"

/*!
@ingroup SpaceLanguage
@{
*/

namespace SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage
{
	namespace Grammar
	{
		using namespace SpaceGameEngine::CommonParser::Parser::Grammar;

		using Expr = Rule<SGE_STR("Expr"),
						  Select<
							  RuleReference<SGE_STR("Tuple")>,
							  MatchTokenType<CommonParser::Lexer::TokenTypes::Identifier>,
							  MatchTokenType<CommonParser::Lexer::TokenTypes::IntegerLiteral>,
							  MatchTokenType<CommonParser::Lexer::TokenTypes::FloatLiteral>,
							  MatchTokenType<CommonParser::Lexer::TokenTypes::DoubleLiteral>,
							  MatchTokenType<CommonParser::Lexer::TokenTypes::StringLiteral>,
							  MatchTokenType<SpaceLanguage::SpaceMetaLanguage::TokenTypes::BooleanLiteral>>>;

		using Tuple = Rule<SGE_STR("Tuple"),
						   Sequence<
							   MatchTokenType<CommonParser::Lexer::TokenTypes::LeftBracket>,
							   Repeat<RuleReference<SGE_STR("Expr")>>,
							   MatchTokenType<CommonParser::Lexer::TokenTypes::RightBracket>>>;

		using Program = Rule<SGE_STR("Program"),
							 Repeat<RuleReference<SGE_STR("Expr")>, 0, UINT64_MAX, true>>;

		using SpaceMetaLanguage = Language<Expr, SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Grammar::Tuple, Program>;
	}

	SPACE_LANGUAGE_API Pair<SpaceGameEngine::Optional<CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode>, Vector<CommonParser::ParserError>> Parse(const Vector<CommonParser::Lexer::Token>& tokens);
}

/*!
@}
*/