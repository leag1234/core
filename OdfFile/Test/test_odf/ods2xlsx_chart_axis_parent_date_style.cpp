// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// ODS -> XLSX: a chart axis may use a data style from either the embedded
// chart's styles.xml or the spreadsheet's styles.xml. The embedded chart is
// read as a separate ODF document, so both sources must remain visible.

#include "gtest/gtest.h"

#include "common.h"

TEST(OdsToXlsxChart, AxisUsesObjectDateStyle)
{
	const std::wstring dir = convert_odf_to_ooxml_dir(L"ExampleFiles/chart_axis_object_date_style.ods");
	ASSERT_FALSE(dir.empty()) << "ODS -> XLSX conversion failed";

	const std::wstring xml = read_part(dir, L"xl/charts/chart1.xml");
	ASSERT_FALSE(xml.empty()) << "xl/charts/chart1.xml is missing";
	EXPECT_TRUE(is_well_formed(xml));
	EXPECT_NE(xml.find(L"formatCode=\"dd\\.mm\\.yy\""), std::wstring::npos) << xml;
}

TEST(OdsToXlsxChart, AxisUsesParentDateStyle)
{
	const std::wstring dir = convert_odf_to_ooxml_dir(L"ExampleFiles/chart_axis_parent_date_style.ods");
	ASSERT_FALSE(dir.empty()) << "ODS -> XLSX conversion failed";

	const std::wstring xml = read_part(dir, L"xl/charts/chart1.xml");
	ASSERT_FALSE(xml.empty()) << "xl/charts/chart1.xml is missing";
	EXPECT_TRUE(is_well_formed(xml));
	EXPECT_NE(xml.find(L"formatCode=\"dd\\.mm\\.yy\""), std::wstring::npos) << xml;
}
