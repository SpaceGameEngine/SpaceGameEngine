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
#include "SpaceMetaLanguage/Lexer.h"
#include "gtest/gtest.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonParser::Lexer;
using namespace SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage;

inline void CheckSpaceMetaLanguageToken(const SpaceGameEngine::CommonParser::Lexer::Token& token, SpaceGameEngine::CommonParser::Lexer::TokenType type, const SpaceGameEngine::String& content, SpaceGameEngine::SizeType line, SpaceGameEngine::SizeType column)
{
	ASSERT_EQ(token.GetType(), type);
	ASSERT_EQ(token.GetContent(), content);
	ASSERT_EQ(token.GetLine(), line);
	ASSERT_EQ(token.GetColumn(), column);
}

TEST(SpaceMetaLanguage_GetTokens, EmptyTest)
{
	auto result1 = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR(""));
	ASSERT_EQ(result1.m_Second.GetSize(), 0);
	ASSERT_EQ(result1.m_First.GetSize(), 0);

	// separators and comments are all removed
	auto result2 = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR(" \t\r\n\n// comment line\n/* comment\nblock */\r\n"));
	ASSERT_EQ(result2.m_Second.GetSize(), 0);
	ASSERT_EQ(result2.m_First.GetSize(), 0);
}

TEST(SpaceMetaLanguage_GetTokens, LiteralTest)
{
	auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR(R"((add 1 2.5f 3.25 "str" true false))"));
	ASSERT_EQ(result.m_Second.GetSize(), 0);
	ASSERT_EQ(result.m_First.GetSize(), 9);
	CheckSpaceMetaLanguageToken(result.m_First[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::LeftBracket, SGE_STR("("), 1, 1);
	CheckSpaceMetaLanguageToken(result.m_First[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("add"), 1, 2);
	CheckSpaceMetaLanguageToken(result.m_First[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral, SGE_STR("1"), 1, 6);
	CheckSpaceMetaLanguageToken(result.m_First[3], SpaceGameEngine::CommonParser::Lexer::TokenTypes::FloatLiteral, SGE_STR("2.5"), 1, 8);
	CheckSpaceMetaLanguageToken(result.m_First[4], SpaceGameEngine::CommonParser::Lexer::TokenTypes::DoubleLiteral, SGE_STR("3.25"), 1, 13);
	CheckSpaceMetaLanguageToken(result.m_First[5], SpaceGameEngine::CommonParser::Lexer::TokenTypes::StringLiteral, SGE_STR("str"), 1, 18);
	CheckSpaceMetaLanguageToken(result.m_First[6], SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::TokenTypes::BooleanLiteral, SGE_STR("true"), 1, 24);
	CheckSpaceMetaLanguageToken(result.m_First[7], SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::TokenTypes::BooleanLiteral, SGE_STR("false"), 1, 29);
	CheckSpaceMetaLanguageToken(result.m_First[8], SpaceGameEngine::CommonParser::Lexer::TokenTypes::RightBracket, SGE_STR(")"), 1, 34);
}

TEST(SpaceMetaLanguage_GetTokens, BooleanLiteralTest)
{
	// only the exact "true" and "false" are boolean literals
	auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("true false True FALSE true_value falsey"));
	ASSERT_EQ(result.m_Second.GetSize(), 0);
	ASSERT_EQ(result.m_First.GetSize(), 6);
	CheckSpaceMetaLanguageToken(result.m_First[0], SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::TokenTypes::BooleanLiteral, SGE_STR("true"), 1, 1);
	CheckSpaceMetaLanguageToken(result.m_First[1], SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::TokenTypes::BooleanLiteral, SGE_STR("false"), 1, 6);
	CheckSpaceMetaLanguageToken(result.m_First[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("True"), 1, 12);
	CheckSpaceMetaLanguageToken(result.m_First[3], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("FALSE"), 1, 17);
	CheckSpaceMetaLanguageToken(result.m_First[4], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("true_value"), 1, 23);
	CheckSpaceMetaLanguageToken(result.m_First[5], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("falsey"), 1, 34);
}

TEST(SpaceMetaLanguage_GetTokens, NegativeNumberLiteralTest)
{
	auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("(- -1 -2.5f -3.75 0)"));
	ASSERT_EQ(result.m_Second.GetSize(), 0);
	ASSERT_EQ(result.m_First.GetSize(), 7);
	CheckSpaceMetaLanguageToken(result.m_First[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::LeftBracket, SGE_STR("("), 1, 1);
	// a standalone '-' is a symbol, so it becomes an identifier
	CheckSpaceMetaLanguageToken(result.m_First[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("-"), 1, 2);
	CheckSpaceMetaLanguageToken(result.m_First[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral, SGE_STR("-1"), 1, 4);
	CheckSpaceMetaLanguageToken(result.m_First[3], SpaceGameEngine::CommonParser::Lexer::TokenTypes::FloatLiteral, SGE_STR("-2.5"), 1, 7);
	CheckSpaceMetaLanguageToken(result.m_First[4], SpaceGameEngine::CommonParser::Lexer::TokenTypes::DoubleLiteral, SGE_STR("-3.75"), 1, 13);
	CheckSpaceMetaLanguageToken(result.m_First[5], SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral, SGE_STR("0"), 1, 19);
	CheckSpaceMetaLanguageToken(result.m_First[6], SpaceGameEngine::CommonParser::Lexer::TokenTypes::RightBracket, SGE_STR(")"), 1, 20);

	// only the '-' adjacent to the number is combined
	auto result2 = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("--1"));
	ASSERT_EQ(result2.m_Second.GetSize(), 0);
	ASSERT_EQ(result2.m_First.GetSize(), 2);
	CheckSpaceMetaLanguageToken(result2.m_First[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("-"), 1, 1);
	CheckSpaceMetaLanguageToken(result2.m_First[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral, SGE_STR("-1"), 1, 2);
}

TEST(SpaceMetaLanguage_GetTokens, SymbolIdentifierTest)
{
	// symbols are transformed into identifiers and adjacent identifiers are combined into one
	auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("+ <= a.b foo-bar? !#$%&*+,-./:;<=>?@\\^|~` [x]"));
	ASSERT_EQ(result.m_Second.GetSize(), 0);
	ASSERT_EQ(result.m_First.GetSize(), 8);
	CheckSpaceMetaLanguageToken(result.m_First[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("+"), 1, 1);
	CheckSpaceMetaLanguageToken(result.m_First[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("<="), 1, 3);
	CheckSpaceMetaLanguageToken(result.m_First[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("a.b"), 1, 6);
	CheckSpaceMetaLanguageToken(result.m_First[3], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("foo-bar?"), 1, 10);
	CheckSpaceMetaLanguageToken(result.m_First[4], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("!#$%&*+,-./:;<=>?@\\^|~`"), 1, 19);
	// brackets other than '(' and ')' are not transformed
	CheckSpaceMetaLanguageToken(result.m_First[5], SpaceGameEngine::CommonParser::Lexer::TokenTypes::LeftSquareBracket, SGE_STR("["), 1, 43);
	CheckSpaceMetaLanguageToken(result.m_First[6], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("x"), 1, 44);
	CheckSpaceMetaLanguageToken(result.m_First[7], SpaceGameEngine::CommonParser::Lexer::TokenTypes::RightSquareBracket, SGE_STR("]"), 1, 45);
}

TEST(SpaceMetaLanguage_GetTokens, MultipleLineTest)
{
	auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("// comment line\n(a /* comment\nblock */ b)\r\n\t\"s\" 'c'"));
	ASSERT_EQ(result.m_Second.GetSize(), 0);
	ASSERT_EQ(result.m_First.GetSize(), 6);
	CheckSpaceMetaLanguageToken(result.m_First[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::LeftBracket, SGE_STR("("), 2, 1);
	CheckSpaceMetaLanguageToken(result.m_First[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("a"), 2, 2);
	CheckSpaceMetaLanguageToken(result.m_First[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("b"), 3, 10);
	CheckSpaceMetaLanguageToken(result.m_First[3], SpaceGameEngine::CommonParser::Lexer::TokenTypes::RightBracket, SGE_STR(")"), 3, 11);
	CheckSpaceMetaLanguageToken(result.m_First[4], SpaceGameEngine::CommonParser::Lexer::TokenTypes::StringLiteral, SGE_STR("s"), 4, 2);
	CheckSpaceMetaLanguageToken(result.m_First[5], SpaceGameEngine::CommonParser::Lexer::TokenTypes::CharacterLiteral, SGE_STR("c"), 4, 6);
}

TEST(SpaceMetaLanguage_GetTokens, ErrorTest)
{
	auto result1 = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("(a \"abc"));
	ASSERT_EQ(result1.m_Second.GetSize(), 1);
	ASSERT_EQ(result1.m_Second[0].GetTypeId(), SpaceGameEngine::CommonParser::Lexer::CppLikeStyleLexer::Detail::ErrorTypeId::StringNotEnd);
	ASSERT_EQ(result1.m_Second[0].GetLine(), 1);
	ASSERT_EQ(result1.m_Second[0].GetColumn(), 8);
	ASSERT_EQ(result1.m_First.GetSize(), 2);
	CheckSpaceMetaLanguageToken(result1.m_First[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::LeftBracket, SGE_STR("("), 1, 1);
	CheckSpaceMetaLanguageToken(result1.m_First[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("a"), 1, 2);

	auto result2 = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("(a /* x"));
	ASSERT_EQ(result2.m_Second.GetSize(), 1);
	ASSERT_EQ(result2.m_Second[0].GetTypeId(), SpaceGameEngine::CommonParser::Lexer::CppLikeStyleLexer::Detail::ErrorTypeId::CommentBlockNotEnd);
	ASSERT_EQ(result2.m_Second[0].GetLine(), 1);
	ASSERT_EQ(result2.m_Second[0].GetColumn(), 8);
	ASSERT_EQ(result2.m_First.GetSize(), 2);
	CheckSpaceMetaLanguageToken(result2.m_First[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::LeftBracket, SGE_STR("("), 1, 1);
	CheckSpaceMetaLanguageToken(result2.m_First[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("a"), 1, 2);
}