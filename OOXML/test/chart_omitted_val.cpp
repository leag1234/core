/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */
// A chart setting whose val is omitted has the default that dml-chart.xsd gives. python-pptx omits a val that is the
// default: <c:varyColors/> gives each slice of a pie its colour, and <c:legendPos/> puts the legend on the right.

#include "../XlsxFormat/Chart/ChartSerialize.h"

#include <gtest/gtest.h>

#include <string>

using namespace OOX::Spreadsheet;

namespace
{
	// Reads what an element of a chart part holds.
	template <class T>
	void Read(T& element, const std::wstring& children)
	{
		XmlUtils::CXmlLiteReader reader;
		ASSERT_TRUE(reader.FromString(L"<c:x xmlns:c=\"http://schemas.openxmlformats.org/drawingml/2006/chart\">" + children + L"</c:x>"));
		ASSERT_TRUE(reader.ReadNextNode());
		element.fromXML(reader);
	}
}

TEST(ChartOmittedVal, BooleanIsTrue)
{
	CT_PieChart pie;
	Read(pie, L"<c:varyColors/>");
	ASSERT_TRUE(pie.m_varyColors.IsInit());
	EXPECT_TRUE(*pie.m_varyColors);
}

TEST(ChartOmittedVal, EnumHasTheDefaultOfItsType)
{
	CT_Legend legend;
	Read(legend, L"<c:legendPos/>");
	ASSERT_TRUE(legend.m_legendPos.IsInit());
	EXPECT_EQ(L"r", legend.m_legendPos->ToString());
}

TEST(ChartOmittedVal, GivenValIsKept)
{
	CT_PieChart pie;
	Read(pie, L"<c:varyColors val=\"0\"/>");
	ASSERT_TRUE(pie.m_varyColors.IsInit());
	EXPECT_FALSE(*pie.m_varyColors);

	CT_Legend legend;
	Read(legend, L"<c:legendPos val=\"b\"/>");
	ASSERT_TRUE(legend.m_legendPos.IsInit());
	EXPECT_EQ(L"b", legend.m_legendPos->ToString());
}

TEST(ChartOmittedVal, AbsentSettingIsNotSet)
{
	CT_PieChart pie;
	Read(pie, L"");
	EXPECT_FALSE(pie.m_varyColors.IsInit());

	CT_Legend legend;
	Read(legend, L"");
	EXPECT_FALSE(legend.m_legendPos.IsInit());
}

// Every enum of dml-chart.xsd whose val has a default.
TEST(ChartOmittedVal, DefaultsAreThoseOfTheSchema)
{
	EXPECT_EQ(L"col", CBarDir().ToString());
	EXPECT_EQ(L"clustered", CBarGrouping().ToString());
	EXPECT_EQ(L"thousands", CBuiltInUnit().ToString());
	EXPECT_EQ(L"zero", CDispBlanksAs().ToString());
	EXPECT_EQ(L"both", CErrBarType().ToString());
	EXPECT_EQ(L"fixedVal", CErrValType().ToString());
	EXPECT_EQ(L"standard", CGrouping().ToString());
	EXPECT_EQ(L"factor", CLayoutMode().ToString());
	EXPECT_EQ(L"outer", CLayoutTarget().ToString());
	EXPECT_EQ(L"r", CLegendPos().ToString());
	EXPECT_EQ(L"pie", COfPieType().ToString());
	EXPECT_EQ(L"minMax", COrientation().ToString());
	EXPECT_EQ(L"standard", CRadarStyle().ToString());
	EXPECT_EQ(L"marker", CScatterStyle().ToString());
	EXPECT_EQ(L"box", CShapeType().ToString());
	EXPECT_EQ(L"area", CSizeRepresents().ToString());
	EXPECT_EQ(L"auto", CSplitType().ToString());
	EXPECT_EQ(L"nextTo", CTickLblPos().ToString());
	EXPECT_EQ(L"cross", CTickMark().ToString());
	EXPECT_EQ(L"days", CTimeUnit().ToString());
	EXPECT_EQ(L"linear", CTrendlineType().ToString());
}
