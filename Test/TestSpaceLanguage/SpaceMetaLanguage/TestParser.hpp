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
#include "SpaceMetaLanguage/Parser.h"
#include "gtest/gtest.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonParser::Parser;
using namespace SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage;

// Program -> Repeat<Expr> -> Expr...
inline const SpaceGameEngine::Vector<SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode>& GetSpaceMetaLanguageProgramExprs(const SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode& program)
{
	return program.GetChildren()[0].GetChildren();
}

// Tuple -> Sequence<LeftBracket, Repeat<Expr>, RightBracket> -> Repeat<Expr> -> Expr...
inline const SpaceGameEngine::Vector<SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode>& GetSpaceMetaLanguageTupleExprs(const SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode& tuple)
{
	return tuple.GetChildren()[0].GetChildren()[1].GetChildren();
}

// Expr -> Select<...> -> Tuple or MatchTokenType<...>
inline const SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode& GetSpaceMetaLanguageExprContent(const SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode& expr)
{
	return expr.GetChildren()[0].GetChildren()[0];
}

inline SpaceGameEngine::SizeType CountSpaceMetaLanguageNodes(const SpaceGameEngine::Char* prule_name, const SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode& node)
{
	SpaceGameEngine::SizeType count = 0;
	SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::Visit(prule_name, node, [&](const SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode&) { ++count; });
	return count;
}

inline void CheckSpaceMetaLanguageAtomExpr(const SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode& expr, SpaceGameEngine::CommonParser::Lexer::TokenType type, const SpaceGameEngine::String& content)
{
	ASSERT_TRUE(SpaceGameEngine::IsSameCString(expr.GetName(), SGE_STR("Expr")));
	ASSERT_TRUE(expr.GetBeginTokenIter() + 1 == expr.GetEndTokenIter());
	ASSERT_EQ(expr.GetBeginTokenIter()->GetType(), type);
	ASSERT_EQ(expr.GetBeginTokenIter()->GetContent(), content);
	ASSERT_FALSE(SpaceGameEngine::IsSameCString(GetSpaceMetaLanguageExprContent(expr).GetName(), SGE_STR("Tuple")));
}

TEST(SpaceMetaLanguage_Parse, EmptyProgramTest)
{
	SpaceGameEngine::Vector<SpaceGameEngine::CommonParser::Lexer::Token> tokens;
	auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Parse(tokens);
	ASSERT_EQ(result.m_Second.GetSize(), 0);
	ASSERT_TRUE(result.m_First.HasValue());
	const auto& program = result.m_First.Get();
	ASSERT_TRUE(IsSameCString(program.GetName(), SGE_STR("Program")));
	ASSERT_EQ(GetSpaceMetaLanguageProgramExprs(program).GetSize(), 0);
	ASSERT_EQ(CountSpaceMetaLanguageNodes(SGE_STR("Expr"), program), 0);

	// only comments and separators
	auto lex_result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("// comment\n/* comment */ \t\n"));
	ASSERT_EQ(lex_result.m_Second.GetSize(), 0);
	auto result2 = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Parse(lex_result.m_First);
	ASSERT_EQ(result2.m_Second.GetSize(), 0);
	ASSERT_TRUE(result2.m_First.HasValue());
	ASSERT_EQ(GetSpaceMetaLanguageProgramExprs(result2.m_First.Get()).GetSize(), 0);
}

TEST(SpaceMetaLanguage_Parse, AtomTest)
{
	auto lex_result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR(R"(foo 1 -2 3.5f 4.25 "str" true false)"));
	ASSERT_EQ(lex_result.m_Second.GetSize(), 0);
	const auto& tokens = lex_result.m_First;
	ASSERT_EQ(tokens.GetSize(), 8);

	auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Parse(tokens);
	ASSERT_EQ(result.m_Second.GetSize(), 0);
	ASSERT_TRUE(result.m_First.HasValue());
	const auto& program = result.m_First.Get();
	ASSERT_TRUE(IsSameCString(program.GetName(), SGE_STR("Program")));
	ASSERT_TRUE(program.GetBeginTokenIter() == tokens.GetConstBegin());
	ASSERT_TRUE(program.GetEndTokenIter() == tokens.GetConstEnd());
	ASSERT_EQ(CountSpaceMetaLanguageNodes(SGE_STR("Tuple"), program), 0);
	ASSERT_EQ(CountSpaceMetaLanguageNodes(SGE_STR("Expr"), program), 8);

	const auto& exprs = GetSpaceMetaLanguageProgramExprs(program);
	ASSERT_EQ(exprs.GetSize(), 8);
	CheckSpaceMetaLanguageAtomExpr(exprs[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("foo"));
	CheckSpaceMetaLanguageAtomExpr(exprs[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral, SGE_STR("1"));
	CheckSpaceMetaLanguageAtomExpr(exprs[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral, SGE_STR("-2"));
	CheckSpaceMetaLanguageAtomExpr(exprs[3], SpaceGameEngine::CommonParser::Lexer::TokenTypes::FloatLiteral, SGE_STR("3.5"));
	CheckSpaceMetaLanguageAtomExpr(exprs[4], SpaceGameEngine::CommonParser::Lexer::TokenTypes::DoubleLiteral, SGE_STR("4.25"));
	CheckSpaceMetaLanguageAtomExpr(exprs[5], SpaceGameEngine::CommonParser::Lexer::TokenTypes::StringLiteral, SGE_STR("str"));
	CheckSpaceMetaLanguageAtomExpr(exprs[6], SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::TokenTypes::BooleanLiteral, SGE_STR("true"));
	CheckSpaceMetaLanguageAtomExpr(exprs[7], SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::TokenTypes::BooleanLiteral, SGE_STR("false"));
}

TEST(SpaceMetaLanguage_Parse, TupleTest)
{
	auto lex_result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("(add 1 (mul 2 3) ())"));
	ASSERT_EQ(lex_result.m_Second.GetSize(), 0);
	const auto& tokens = lex_result.m_First;
	ASSERT_EQ(tokens.GetSize(), 11);

	auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Parse(tokens);
	ASSERT_EQ(result.m_Second.GetSize(), 0);
	ASSERT_TRUE(result.m_First.HasValue());
	const auto& program = result.m_First.Get();
	ASSERT_EQ(CountSpaceMetaLanguageNodes(SGE_STR("Tuple"), program), 3);
	ASSERT_EQ(CountSpaceMetaLanguageNodes(SGE_STR("Expr"), program), 8);

	// tuples are visited in pre-order
	const SpaceGameEngine::SizeType expected_tuple_ranges[3][2] = {{0, 11}, {3, 8}, {8, 10}};
	SpaceGameEngine::SizeType tuple_index = 0;
	SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::Visit(SGE_STR("Tuple"), program, [&](const SpaceGameEngine::CommonParser::Parser::AbstractSyntaxTree::AbstractSyntaxTreeNode& node) {
		ASSERT_LT(tuple_index, 3);
		ASSERT_TRUE(node.GetBeginTokenIter() == tokens.GetConstBegin() + expected_tuple_ranges[tuple_index][0]);
		ASSERT_TRUE(node.GetEndTokenIter() == tokens.GetConstBegin() + expected_tuple_ranges[tuple_index][1]);
		++tuple_index;
	});
	ASSERT_EQ(tuple_index, 3);

	const auto& top_exprs = GetSpaceMetaLanguageProgramExprs(program);
	ASSERT_EQ(top_exprs.GetSize(), 1);
	const auto& outer_tuple = GetSpaceMetaLanguageExprContent(top_exprs[0]);
	ASSERT_TRUE(IsSameCString(outer_tuple.GetName(), SGE_STR("Tuple")));

	const auto& outer_exprs = GetSpaceMetaLanguageTupleExprs(outer_tuple);
	ASSERT_EQ(outer_exprs.GetSize(), 4);
	CheckSpaceMetaLanguageAtomExpr(outer_exprs[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("add"));
	CheckSpaceMetaLanguageAtomExpr(outer_exprs[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral, SGE_STR("1"));

	const auto& inner_tuple = GetSpaceMetaLanguageExprContent(outer_exprs[2]);
	ASSERT_TRUE(IsSameCString(inner_tuple.GetName(), SGE_STR("Tuple")));
	const auto& inner_exprs = GetSpaceMetaLanguageTupleExprs(inner_tuple);
	ASSERT_EQ(inner_exprs.GetSize(), 3);
	CheckSpaceMetaLanguageAtomExpr(inner_exprs[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("mul"));
	CheckSpaceMetaLanguageAtomExpr(inner_exprs[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral, SGE_STR("2"));
	CheckSpaceMetaLanguageAtomExpr(inner_exprs[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::IntegerLiteral, SGE_STR("3"));

	const auto& empty_tuple = GetSpaceMetaLanguageExprContent(outer_exprs[3]);
	ASSERT_TRUE(IsSameCString(empty_tuple.GetName(), SGE_STR("Tuple")));
	ASSERT_EQ(GetSpaceMetaLanguageTupleExprs(empty_tuple).GetSize(), 0);
}

TEST(SpaceMetaLanguage_Parse, MultipleExprTest)
{
	auto lex_result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("(set x -1.5f)\n// comment\n(print \"x\" x)\nend"));
	ASSERT_EQ(lex_result.m_Second.GetSize(), 0);
	const auto& tokens = lex_result.m_First;
	ASSERT_EQ(tokens.GetSize(), 11);

	auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Parse(tokens);
	ASSERT_EQ(result.m_Second.GetSize(), 0);
	ASSERT_TRUE(result.m_First.HasValue());
	const auto& program = result.m_First.Get();
	ASSERT_EQ(CountSpaceMetaLanguageNodes(SGE_STR("Tuple"), program), 2);

	const auto& exprs = GetSpaceMetaLanguageProgramExprs(program);
	ASSERT_EQ(exprs.GetSize(), 3);

	const auto& tuple1 = GetSpaceMetaLanguageExprContent(exprs[0]);
	ASSERT_TRUE(IsSameCString(tuple1.GetName(), SGE_STR("Tuple")));
	ASSERT_TRUE(tuple1.GetBeginTokenIter() == tokens.GetConstBegin());
	ASSERT_TRUE(tuple1.GetEndTokenIter() == tokens.GetConstBegin() + 5);
	const auto& tuple1_exprs = GetSpaceMetaLanguageTupleExprs(tuple1);
	ASSERT_EQ(tuple1_exprs.GetSize(), 3);
	CheckSpaceMetaLanguageAtomExpr(tuple1_exprs[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("set"));
	CheckSpaceMetaLanguageAtomExpr(tuple1_exprs[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("x"));
	CheckSpaceMetaLanguageAtomExpr(tuple1_exprs[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::FloatLiteral, SGE_STR("-1.5"));

	const auto& tuple2 = GetSpaceMetaLanguageExprContent(exprs[1]);
	ASSERT_TRUE(IsSameCString(tuple2.GetName(), SGE_STR("Tuple")));
	ASSERT_TRUE(tuple2.GetBeginTokenIter() == tokens.GetConstBegin() + 5);
	ASSERT_TRUE(tuple2.GetEndTokenIter() == tokens.GetConstBegin() + 10);
	ASSERT_EQ(tuple2.GetBeginTokenIter()->GetLine(), 3);
	const auto& tuple2_exprs = GetSpaceMetaLanguageTupleExprs(tuple2);
	ASSERT_EQ(tuple2_exprs.GetSize(), 3);
	CheckSpaceMetaLanguageAtomExpr(tuple2_exprs[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("print"));
	CheckSpaceMetaLanguageAtomExpr(tuple2_exprs[1], SpaceGameEngine::CommonParser::Lexer::TokenTypes::StringLiteral, SGE_STR("x"));
	CheckSpaceMetaLanguageAtomExpr(tuple2_exprs[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("x"));

	CheckSpaceMetaLanguageAtomExpr(exprs[2], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("end"));
}

TEST(SpaceMetaLanguage_Parse, ErrorTest)
{
	// unclosed tuple
	{
		auto lex_result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("(a (b c)"));
		ASSERT_EQ(lex_result.m_Second.GetSize(), 0);
		auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Parse(lex_result.m_First);
		ASSERT_TRUE(result.m_First.HasValue());
		ASSERT_EQ(GetSpaceMetaLanguageProgramExprs(result.m_First.Get()).GetSize(), 0);
		ASSERT_EQ(result.m_Second.GetSize(), 1);
		ASSERT_EQ(result.m_Second[0].GetTypeId(), SpaceGameEngine::CommonParser::Parser::TopDownParser::ErrorTypeId::RemainingTokensAfterParsing);
		ASSERT_EQ(result.m_Second[0].GetLine(), 1);
		ASSERT_EQ(result.m_Second[0].GetColumn(), 1);
	}
	// redundant right bracket
	{
		auto lex_result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("(a) b\n)"));
		ASSERT_EQ(lex_result.m_Second.GetSize(), 0);
		auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Parse(lex_result.m_First);
		ASSERT_TRUE(result.m_First.HasValue());
		ASSERT_EQ(GetSpaceMetaLanguageProgramExprs(result.m_First.Get()).GetSize(), 2);
		ASSERT_EQ(result.m_Second.GetSize(), 1);
		ASSERT_EQ(result.m_Second[0].GetTypeId(), SpaceGameEngine::CommonParser::Parser::TopDownParser::ErrorTypeId::RemainingTokensAfterParsing);
		ASSERT_EQ(result.m_Second[0].GetLine(), 2);
		ASSERT_EQ(result.m_Second[0].GetColumn(), 1);
	}
	// character literal is not a valid expression
	{
		auto lex_result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("a 'c'"));
		ASSERT_EQ(lex_result.m_Second.GetSize(), 0);
		auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Parse(lex_result.m_First);
		ASSERT_TRUE(result.m_First.HasValue());
		const auto& exprs = GetSpaceMetaLanguageProgramExprs(result.m_First.Get());
		ASSERT_EQ(exprs.GetSize(), 1);
		CheckSpaceMetaLanguageAtomExpr(exprs[0], SpaceGameEngine::CommonParser::Lexer::TokenTypes::Identifier, SGE_STR("a"));
		ASSERT_EQ(result.m_Second.GetSize(), 1);
		ASSERT_EQ(result.m_Second[0].GetTypeId(), SpaceGameEngine::CommonParser::Parser::TopDownParser::ErrorTypeId::RemainingTokensAfterParsing);
		ASSERT_EQ(result.m_Second[0].GetLine(), 1);
		ASSERT_EQ(result.m_Second[0].GetColumn(), 3);
	}
	// square brackets are not tuple brackets
	{
		auto lex_result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::GetTokens(SGE_STR("(a [b])"));
		ASSERT_EQ(lex_result.m_Second.GetSize(), 0);
		auto result = SpaceGameEngine::SpaceLanguage::SpaceMetaLanguage::Parse(lex_result.m_First);
		ASSERT_TRUE(result.m_First.HasValue());
		ASSERT_EQ(GetSpaceMetaLanguageProgramExprs(result.m_First.Get()).GetSize(), 0);
		ASSERT_EQ(result.m_Second.GetSize(), 1);
		ASSERT_EQ(result.m_Second[0].GetTypeId(), SpaceGameEngine::CommonParser::Parser::TopDownParser::ErrorTypeId::RemainingTokensAfterParsing);
	}
}