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
#include "Attribute.h"

using namespace SpaceGameEngine;
using namespace SpaceGameEngine::CommonIntermediateRepresentation;

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::Attribute);

IntegerAttribute::IntegerAttribute(UInt64 value)
	: m_Value(value)
{
}

IntegerAttribute::~IntegerAttribute()
{
}

void IntegerAttribute::SetValue(UInt64 value)
{
	m_Value = value;
}

UInt64 IntegerAttribute::GetValue() const
{
	return m_Value;
}

SpaceGameEngine::CommonIntermediateRepresentation::Attribute* IntegerAttribute::Clone() const
{
	return DefaultAllocator::New<IntegerAttribute>(*this);
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::IntegerAttribute);

FloatAttribute::FloatAttribute(float value)
	: m_Value(value)
{
}

FloatAttribute::~FloatAttribute()
{
}

void FloatAttribute::SetValue(float value)
{
	m_Value = value;
}

float FloatAttribute::GetValue() const
{
	return m_Value;
}

SpaceGameEngine::CommonIntermediateRepresentation::Attribute* FloatAttribute::Clone() const
{
	return DefaultAllocator::New<FloatAttribute>(*this);
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::FloatAttribute);

DoubleAttribute::DoubleAttribute(double value)
	: m_Value(value)
{
}

DoubleAttribute::~DoubleAttribute()
{
}

void DoubleAttribute::SetValue(double value)
{
	m_Value = value;
}

double DoubleAttribute::GetValue() const
{
	return m_Value;
}

SpaceGameEngine::CommonIntermediateRepresentation::Attribute* DoubleAttribute::Clone() const
{
	return DefaultAllocator::New<DoubleAttribute>(*this);
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::DoubleAttribute);

BooleanAttribute::BooleanAttribute(bool value)
	: m_Value(value)
{
}

BooleanAttribute::~BooleanAttribute()
{
}

void BooleanAttribute::SetValue(bool value)
{
	m_Value = value;
}

bool BooleanAttribute::GetValue() const
{
	return m_Value;
}

SpaceGameEngine::CommonIntermediateRepresentation::Attribute* BooleanAttribute::Clone() const
{
	return DefaultAllocator::New<BooleanAttribute>(*this);
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::BooleanAttribute);

StringAttribute::StringAttribute(const String& value)
	: m_Value(value)
{
}

StringAttribute::StringAttribute(String&& value)
	: m_Value(std::move(value))
{
}

StringAttribute::~StringAttribute()
{
}

void StringAttribute::SetValue(const String& value)
{
	m_Value = value;
}

void StringAttribute::SetValue(String&& value)
{
	m_Value = std::move(value);
}

const String& StringAttribute::GetValue() const
{
	return m_Value;
}

SpaceGameEngine::CommonIntermediateRepresentation::Attribute* StringAttribute::Clone() const
{
	return DefaultAllocator::New<StringAttribute>(*this);
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::StringAttribute);

bool AttributeNotFoundError::Judge(bool found)
{
	return !found;
}

DictionaryAttribute::~DictionaryAttribute()
{
	for (auto iter = m_Attributes.GetBegin(); iter != m_Attributes.GetEnd(); ++iter)
		DefaultAllocator::Delete(iter->m_Second);
}

DictionaryAttribute::DictionaryAttribute(const DictionaryAttribute& other)
{
	for (auto iter = other.m_Attributes.GetConstBegin(); iter != other.m_Attributes.GetConstEnd(); ++iter)
		m_Attributes.Insert(iter->m_First, iter->m_Second->Clone());
}

DictionaryAttribute::DictionaryAttribute(DictionaryAttribute&& other)
	: m_Attributes(std::move(other.m_Attributes))
{
	other.m_Attributes.Clear();
}

SpaceGameEngine::CommonIntermediateRepresentation::DictionaryAttribute& DictionaryAttribute::operator=(const DictionaryAttribute& other)
{
	SGE_ASSERT(SelfAssignmentError, this, &other);

	for (auto iter = m_Attributes.GetBegin(); iter != m_Attributes.GetEnd(); ++iter)
		DefaultAllocator::Delete(iter->m_Second);
	m_Attributes.Clear();

	for (auto iter = other.m_Attributes.GetConstBegin(); iter != other.m_Attributes.GetConstEnd(); ++iter)
		m_Attributes.Insert(iter->m_First, iter->m_Second->Clone());

	return *this;
}

SpaceGameEngine::CommonIntermediateRepresentation::DictionaryAttribute& DictionaryAttribute::operator=(DictionaryAttribute&& other)
{
	SGE_ASSERT(SelfAssignmentError, this, &other);

	for (auto iter = m_Attributes.GetBegin(); iter != m_Attributes.GetEnd(); ++iter)
		DefaultAllocator::Delete(iter->m_Second);

	m_Attributes = std::move(other.m_Attributes);
	other.m_Attributes.Clear();

	return *this;
}

bool DictionaryAttribute::RemoveAttribute(const String& key)
{
	auto iter = m_Attributes.Find(key);
	if (iter != m_Attributes.GetEnd())
	{
		DefaultAllocator::Delete(iter->m_Second);
		m_Attributes.Remove(iter);
		return true;
	}
	else
		return false;
}

SpaceGameEngine::CommonIntermediateRepresentation::Attribute* DictionaryAttribute::QueryAttribute(const String& key)
{
	auto iter = m_Attributes.Find(key);
	if (iter != m_Attributes.GetEnd())
		return iter->m_Second;
	else
		return nullptr;
}

const SpaceGameEngine::CommonIntermediateRepresentation::Attribute* DictionaryAttribute::QueryAttribute(const String& key) const
{
	auto iter = m_Attributes.Find(key);
	if (iter != m_Attributes.GetConstEnd())
		return iter->m_Second;
	else
		return nullptr;
}

SpaceGameEngine::CommonIntermediateRepresentation::Attribute& DictionaryAttribute::GetAttribute(const String& key)
{
	auto iter = m_Attributes.Find(key);
	SGE_CHECK(AttributeNotFoundError, iter != m_Attributes.GetEnd());
	return *iter->m_Second;
}

const SpaceGameEngine::CommonIntermediateRepresentation::Attribute& DictionaryAttribute::GetAttribute(const String& key) const
{
	auto iter = m_Attributes.Find(key);
	SGE_CHECK(AttributeNotFoundError, iter != m_Attributes.GetConstEnd());
	return *iter->m_Second;
}

SpaceGameEngine::CommonIntermediateRepresentation::Attribute* DictionaryAttribute::Clone() const
{
	return DefaultAllocator::New<DictionaryAttribute>(*this);
}

SGE_DEFINE_TYPE_ID(COMMON_INTERMEDIATE_REPRESENTATION_API, SpaceGameEngine::CommonIntermediateRepresentation::DictionaryAttribute);
