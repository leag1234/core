// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// ODS -> XLSX: LibreOffice can store a German locale-sourced date style with
// short day/month elements while still rendering them with leading zeroes.
// The reader must preserve that locale behavior in the XLSX format code.

#include "gtest/gtest.h"

#include "common.h"

TEST(OdsToXlsxDateStyle, LocaleSourceUsesLongDayAndMonth)
{
	const std::wstring dir = convert_odf_to_ooxml_dir(L"ExampleFiles/ods2xlsx_date_style_locale_source.ods");
	ASSERT_FALSE(dir.empty()) << "ODS -> XLSX conversion failed";

	const std::wstring xml = read_part(dir, L"xl/styles.xml");
	ASSERT_FALSE(xml.empty()) << "xl/styles.xml is missing";
	EXPECT_TRUE(is_well_formed(xml));
	EXPECT_NE(xml.find(L"formatCode=\"dd\\.mm\\.yy\""), std::wstring::npos) << xml;
}

// LibreOffice with German regional settings leaves number:language out of the date style. The language is then only
// in the default cell style of the document.
TEST(OdsToXlsxDateStyle, LocaleSourceWithoutLanguageUsesTheDefaultCellStyle)
{
	const std::wstring dir = convert_odf_to_ooxml_dir(L"ExampleFiles/ods2xlsx_date_style_default_language.ods");
	ASSERT_FALSE(dir.empty()) << "ODS -> XLSX conversion failed";

	const std::wstring xml = read_part(dir, L"xl/styles.xml");
	ASSERT_FALSE(xml.empty()) << "xl/styles.xml is missing";
	EXPECT_TRUE(is_well_formed(xml));
	EXPECT_NE(xml.find(L"formatCode=\"dd\\.mm\\.yy\""), std::wstring::npos) << xml;
}

// Same file with English in the default cell style: the short day and month stay short.
TEST(OdsToXlsxDateStyle, LocaleSourceWithoutLanguageStaysShortInOtherLanguages)
{
	const std::wstring dir = convert_odf_to_ooxml_dir(L"ExampleFiles/ods2xlsx_date_style_default_language_en.ods");
	ASSERT_FALSE(dir.empty()) << "ODS -> XLSX conversion failed";

	const std::wstring xml = read_part(dir, L"xl/styles.xml");
	ASSERT_FALSE(xml.empty()) << "xl/styles.xml is missing";
	EXPECT_NE(xml.find(L"formatCode=\"d\\.m\\.yy\""), std::wstring::npos) << xml;
}
