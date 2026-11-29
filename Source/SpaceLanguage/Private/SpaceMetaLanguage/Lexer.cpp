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
#include "SpaceMetaLanguage/Lexer.h"
#include "LexerUtility.h"
#include "Container/HashSet.hpp"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage;
using namespace SpaceGameEngine::CommonParser::Lexer;

Pair<Vector<CommonParser::Lexer::Token>, Vector<CommonParser::ParserError>> SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(const String& str)
{
	auto tokens_and_errors = CppLikeStyleLexer::GetTokens(str);

	return MakePair(RemoveToken(
						CombineToken(
							TransformToken(CombineToken(
											   CombineToken(
												   CombineToken(tokens_and_errors.m_First,
																{SpaceGameEngine::CommonParser::Lexer::TokenTypes::Subtract, SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral}, SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral),
												   {SpaceGameEngine::CommonParser::Lexer::TokenTypes::Subtract, SpaceGameEngine::CommonParser::Lexer::TokenTypes::FloatLiteral}, SpaceGameEngine::CommonParser::Lexer::TokenTypes::FloatLiteral),
											   {SpaceGameEngine::CommonParser::Lexer::TokenTypes::Subtract, SpaceGameEngine::CommonParser::Lexer::TokenTypes::DoubleLiteral}, SpaceGameEngine::CommonParser::Lexer::TokenTypes::DoubleLiteral),
										   [=](const Token& token) {
											   auto token_type = token.GetType();
											   const auto& content = token.GetContent();

											   if (token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier && (content == SGE_STR("true") || content == SGE_STR("false")))
												   return Token(SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::TokenTypes::BooleanLiteral, content, token.GetLine(), token.GetColumn());

											   if (token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Exclamation ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Hash ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Dollar ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Mod ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::And ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Multiply ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Add ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Comma ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Subtract ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Dot ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Slash ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Colon ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Semicolon ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Less ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Equal ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Greater ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Question ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::At ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Backslash ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Caret ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Vertical ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::Tilde ||
												   token_type == SpaceGameEngine::CommonParser::Lexer::TokenTypes::BackQuote)
												   return Token(SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, content, token.GetLine(), token.GetColumn());
											   return token;
										   }),
							{SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier}, SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, true),
						{SpaceGameEngine::CommonParser::Lexer::TokenTypes::WordSeparator, SpaceGameEngine::CommonParser::Lexer::TokenTypes::LineSeparator, SpaceGameEngine::CommonParser::Lexer::TokenTypes::CommentLine, SpaceGameEngine::CommonParser::Lexer::TokenTypes::CommentBlock}),
					tokens_and_errors.m_Second);
}
