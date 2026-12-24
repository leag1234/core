// SPDX-FileCopyrightText: 2010-2023 Ascensio System SIA
// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

/*
 * (c) Copyright Ascensio System SIA 2010-2023
 *
 * This program is a free software product. You can redistribute it and/or
 * modify it under the terms of the GNU Affero General Public License (AGPL)
 * version 3 as published by the Free Software Foundation. In accordance with
 * Section 7(a) of the GNU AGPL its Section 15 shall be amended to the effect
 * that Ascensio System SIA expressly excludes the warranty of non-infringement
 * of any third-party rights.
 *
 * This program is distributed WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR  PURPOSE. For
 * details, see the GNU AGPL at: http://www.gnu.org/licenses/agpl-3.0.html
 *
 * The  interactive user interfaces in modified source and object code versions
 * of the Program must display Appropriate Legal Notices, as required under
 * Section 5 of the GNU AGPL version 3.
 *
 * All the Product's GUI elements, including illustrations and icon sets, as
 * well as technical writing content are licensed under the terms of the
 * Creative Commons Attribution-ShareAlike 4.0 International. See the License
 * terms at http://creativecommons.org/licenses/by-sa/4.0/legalcode
 *
 */
#include "../../../OOXML/Base/Unit.h"

#include "logging.h"

#include "odf_number_styles_context.h"
#include "../../Common/language_codes.h"
#include "ods_conversion_context.h"

#include "number_style.h"

#include <boost/algorithm/string.hpp>

namespace cpdoccore {

	using namespace odf_types;

namespace odf_writer {


odf_number_styles_context::odf_number_styles_context()
{
}
void odf_number_styles_context::set_odf_context(odf_conversion_context * Context)
{
	odf_context_ = Context;
}
void odf_number_styles_context::create(int oox_num_fmt, std::wstring formatCode, bool field_picture)
{
	if (oox_num_fmt < 164) return create_default(oox_num_fmt, formatCode);

	number_format_state state;

	state.oox_num_fmt = oox_num_fmt;
	state.style_name = std::wstring(L"NF1000") + boost::lexical_cast<std::wstring>( number_format_array_.size() + 1);
	state.ods_type = office_value_type::Custom;
	state.language_code = 0;
	state.field_picture = field_picture;

//////////////////////////////

	boost::algorithm::split(state.format_code, formatCode, boost::algorithm::is_any_of(L";"), boost::algorithm::token_compress_on);

	if (state.format_code.size() > 1 && state.format_code[state.format_code.size() - 1].find(L"@") >= 0)
	{
		state.format_code.pop_back();
	}

	number_format_array_.push_back(state);
	named_link_map_[oox_num_fmt] = (int)number_format_array_.size() - 1;

	detect_format(number_format_array_.back());
}


void odf_number_styles_context::create_default(int oox_num_fmt, std::wstring formatCode)
{
	number_format_state state;
	
	state.oox_num_fmt = oox_num_fmt;
	state.ods_type = office_value_type::Custom;
	state.language_code = 0;

	if (oox_num_fmt == 0 && formatCode.empty()) 
	{
		//general
	}
	else
		state.style_name = std::wstring(L"NF1000") + boost::lexical_cast<std::wstring>( number_format_array_.size()+1);

	switch (oox_num_fmt)
	{
	case 1:		formatCode = L"0";					state.ods_type =office_value_type::Float; break;
	case 2:		formatCode = L"0.00";				state.ods_type =office_value_type::Float; break;
	case 3:		formatCode = L"#,##0";				state.ods_type =office_value_type::Float; break;
	case 4:		formatCode = L"#,##0.00";			state.ods_type =office_value_type::Float; break;
	
	case 9:		formatCode = L"0%";					state.ods_type =office_value_type::Percentage; break;
	case 10:	formatCode = L"0.00%";				state.ods_type =office_value_type::Percentage; break;
	
	case 11:	formatCode = L"0.00E+00";			state.ods_type =office_value_type::Scientific; break;
	case 12:	formatCode = L"# ?/?";				state.ods_type =office_value_type::Fraction; break;
	case 13:	formatCode = L"# ??/??";			state.ods_type =office_value_type::Fraction; break;
	
	case 14:	formatCode = L"mm-dd-yy";			state.ods_type =office_value_type::Date; break;
	case 15:	formatCode = L"d-mmm-yy";			state.ods_type =office_value_type::Date; break;
	case 16:	formatCode = L"d-mmm";				state.ods_type =office_value_type::Date; break;
	case 17:	formatCode = L"mmm-yy";				state.ods_type =office_value_type::Date; break;

	case 18:	formatCode = L"h:mm AM/PM";			state.ods_type =office_value_type::Time; break;
	case 19:	formatCode = L"h:mm:ss AM/PM";		state.ods_type =office_value_type::Time; break;
	case 20:	formatCode = L"h:mm";				state.ods_type =office_value_type::Time; break;
	case 21:	formatCode = L"h:mm:ss";			state.ods_type =office_value_type::Time; break;
	case 22:	formatCode = L"m/d/yy h:mm";		state.ods_type =office_value_type::DateTime; break;

	case 37:	formatCode = L"#,##0 ;(#,##0)";		state.ods_type =office_value_type::Float; break;
	case 38:	formatCode = L"#,##0 ;[Red](#,##0)"; state.ods_type =office_value_type::Float; break;
	case 39:	formatCode = L"#,##0.00;(#,##0.00)"; state.ods_type =office_value_type::Float; break;
	case 40:	formatCode = L"#,##0.00;[Red](#,##0.00)"; state.ods_type =office_value_type::Float; break;

	case 45:	formatCode = L"mm:ss";			state.ods_type =office_value_type::Time; break;
	case 46:	formatCode = L"[h]:mm:ss";		state.ods_type =office_value_type::Time; break;
	case 47:	formatCode = L"mm:ss.0";		state.ods_type =office_value_type::Time; break;

	case 49:	formatCode = L"@";		state.ods_type =office_value_type::String; break;

	default:
////////////////////////////////// with undefined formatCode .. it is set in the file
			 if (oox_num_fmt >= 5  && oox_num_fmt <= 8)		state.ods_type =office_value_type::Currency; 
		else if (oox_num_fmt >= 41 && oox_num_fmt <= 44)	state.ods_type =office_value_type::Currency; 
		
		else if (oox_num_fmt >= 27 && oox_num_fmt <= 31)	state.ods_type =office_value_type::Date;
		else if (oox_num_fmt >= 50 && oox_num_fmt <= 54)	state.ods_type =office_value_type::Date;
		else if (oox_num_fmt >= 57 && oox_num_fmt <= 58)	state.ods_type =office_value_type::Date;
		else if (oox_num_fmt == 36)							state.ods_type =office_value_type::Date;

		else if (oox_num_fmt >= 32 && oox_num_fmt <= 35)	state.ods_type =office_value_type::Time;
		else if (oox_num_fmt >= 55 && oox_num_fmt <= 56)	state.ods_type =office_value_type::Time;

		else if (oox_num_fmt >= 60 && oox_num_fmt <= 62)	state.ods_type =office_value_type::Float;
		else if (oox_num_fmt >= 69 && oox_num_fmt <= 70)	state.ods_type =office_value_type::Float;

		else if (oox_num_fmt >= 67 && oox_num_fmt <= 68)	state.ods_type =office_value_type::Percentage;

		else if (oox_num_fmt >= 71 && oox_num_fmt <= 74)	state.ods_type =office_value_type::Date;
		else if (oox_num_fmt >= 75 && oox_num_fmt <= 80)	state.ods_type =office_value_type::Time;
		else if (oox_num_fmt == 81)							state.ods_type =office_value_type::Date;
	}
    boost::algorithm::split(state.format_code, formatCode, boost::algorithm::is_any_of(L";"), boost::algorithm::token_compress_on);

	if (state.format_code.size() > 1 && state.format_code[state.format_code.size()-1].find(L"@") >= 0)
	{
		state.format_code.pop_back();
	}
////////////////////////////////////////////

	number_format_array_.push_back(state);
	named_link_map_[oox_num_fmt] = (int)number_format_array_.size() - 1;

	detect_format(number_format_array_.back());

}
number_format_state & odf_number_styles_context::add_or_find(int oox_num_fmt, std::wstring formatCode)
{
	const bool field_picture = oox_num_fmt < 0;
	if (oox_num_fmt < 0)
	{
		//not spreadsheet TODO - search by formatCode
		oox_num_fmt = 0xffff + named_link_map_.size();
	}	
	
	if (named_link_map_.count(oox_num_fmt) > 0)
	{
        return number_format_array_[named_link_map_.at(oox_num_fmt)];
	}
	else
	{
		create(oox_num_fmt, formatCode, field_picture);
		return number_format_array_.back();
	}
}

void odf_number_styles_context::process_styles(office_element_ptr root )
{
	for (size_t i = 0; i< number_format_array_.size(); i++)
	{
		create_style(number_format_array_[i]);

		root->add_child_element(styles_elments.back());
	}
}	

void odf_number_styles_context::create_style(number_format_state & state)
{
	office_element_ptr elm;

	switch(state.ods_type)
	{
		case office_value_type::Float:		
		case office_value_type::Scientific:	
		case office_value_type::Fraction:	create_number_style		(state, elm);	break;
		case office_value_type::Currency:	create_currency_style	(state, elm);	break;
		case office_value_type::Percentage:	create_percentage_style	(state, elm);	break;
		case office_value_type::DateTime:	
											state.ods_type = office_value_type::Date;
		case office_value_type::Date:		
											create_date_style		(state, elm);	break;
		case office_value_type::Time:		create_time_style		(state, elm);	break;
		case office_value_type::Boolean:	create_boolean_style	(state, elm);	break;
		case office_value_type::String:		create_text_style		(state, elm);	break;
	}

	number_style_base* number_style_ = dynamic_cast<number_style_base*>(elm.get());
	if (number_style_)
	{
		number_style_->set_style_name(state.style_name);
	}
	
	styles_elments.push_back(elm);		
}

void odf_number_styles_context::create_number_style(number_format_state & state, office_element_ptr & root_elm)
{
	create_element(L"number", L"number-style", root_elm, odf_context_);

	if (false == state.format_code.empty())
	{
		office_element_ptr elm;
	
		create_numbers(state, elm, root_elm);
	}
}
void odf_number_styles_context::create_numbers(number_format_state& state, office_element_ptr& elm, office_element_ptr& root_elm)
{
	_CP_OPT(int) min_digit, min_decimal;
	_CP_OPT(int) separate;

	switch (state.ods_type)
	{
	case office_value_type::Currency:
	case office_value_type::Percentage:
	case office_value_type::Float:		create_element(L"number", L"number", elm, odf_context_); break;
	case office_value_type::Scientific:	create_element(L"number", L"scientific-number", elm, odf_context_); break;
	case office_value_type::Fraction:	create_element(L"number", L"fraction", elm, odf_context_); break;
	}

	office_element_ptr elm_text;

	bool bText = false;
	int indText = -1;
	int indNumber = -1;

	if (state.format_code[0].empty())
	{
		//format not defined .. default
		min_digit = 1;
	}
	else
	{
		std::vector<std::wstring> splits;
		boost::algorithm::split(splits, state.format_code[0], boost::algorithm::is_any_of(L"\\"), boost::algorithm::token_compress_on);

		for (size_t i = 0; i < splits.size(); i++)
		{
			if (std::wstring::npos != splits[i].find(L"\""))
			{
				bText = true;
				indText = (int)i;
				break;
			}
		}
		for (size_t i = 0; i < splits.size(); i++)
		{
			if (i != indText)
			{
				indNumber = (int)i;
				break;
			}
		}

		if (indNumber < 0)
			indNumber = 0;

		// split by space, find #0 - use it ... ???? 
		std::wstring str1;
		boost::wregex re1(L"([^#0.,]+)");

		str1 = boost::regex_replace(splits[indNumber], re1, L"", boost::match_default | boost::format_all);

		size_t pos_separate_1000 = str1.find(L",");
		size_t pos_separate_decimal = str1.find(L".");

		if (pos_separate_decimal != std::wstring::npos)
		{
			std::wstring str2;
			boost::wregex re2(L"([^0]+)");

			str2 = boost::regex_replace(str1.substr(pos_separate_decimal), re2, L"", boost::match_default | boost::format_all);

			if (false == str2.empty())
				min_decimal = str2.length();

			str1 = str1.substr(0, pos_separate_decimal);
		}
		else
		{
			min_decimal = 0;
		}
		{
			std::wstring str2;
			boost::wregex re2(L"([^0]+)");

			str2 = boost::regex_replace(str1, re2, L"", boost::match_default | boost::format_all);

			if (false == str2.empty())
				min_digit = str2.length();
		}
		if (pos_separate_1000 != std::wstring::npos)
		{
			separate = str1.length() - pos_separate_1000 - 1;
		}

		if (bText && root_elm)
		{
			int res1 = (int)splits[indText].find(L"\"");
			int res2 = (int)splits[indText].find(L"\"", res1 + 1);

			if (res2 > 0)
			{
				std::wstring text = splits[indText].substr(res1 + 1, res2 - res1 - 1);

				if (!text.empty())
				{
					if (indText < indNumber) text = text + L" ";
					else					 text = L" " + text;

					create_element(L"number", L"text", elm_text, odf_context_);
					number_text* number_text_ = dynamic_cast<number_text*>(elm_text.get());

					if (number_text_)
						number_text_->add_text(text);
				}
			}
		}
	}

	number_number* number_ = dynamic_cast<number_number*>(elm.get());
	if (number_)
	{
		number_->number_min_integer_digits_ = min_digit;
		number_->number_decimal_places_ = min_decimal.get_value_or(0);

		if (separate)
			number_->number_grouping_ = true;
	}
	number_scientific_number* scientific_ = dynamic_cast<number_scientific_number*>(elm.get());
	if (scientific_)
	{
		scientific_->number_min_integer_digits_ = min_digit;
		scientific_->number_decimal_places_ = min_decimal;
		scientific_->number_min_exponent_digits_ = min_digit;
		scientific_->number_min_decimal_places_ = min_decimal;
		scientific_->number_forced_exponent_sign_ = true;

		if (separate)
			scientific_->number_grouping_ = true;
	}
	number_fraction* fraction_ = dynamic_cast<number_fraction*>(elm.get());
	if (fraction_)
	{
		fraction_->number_min_integer_digits_ = 0;
		fraction_->number_min_numerator_digits_ = min_digit;
		fraction_->number_min_denominator_digits_ = min_digit;

		if (separate)
			fraction_->number_grouping_ = true;
	}
	if (root_elm)
	{
		if (bText)
		{
			if (indText < indNumber)
			{
				root_elm->add_child_element(elm_text);
				root_elm->add_child_element(elm);
			}
			else
			{
				root_elm->add_child_element(elm);
				root_elm->add_child_element(elm_text);
			}
		}
		else
		{
			root_elm->add_child_element(elm);
		}
	}
}
void odf_number_styles_context::create_percentage_style(number_format_state & state, office_element_ptr & root_elm)
{
	create_element(L"number", L"percentage-style", root_elm, odf_context_);
	
	office_element_ptr elm;

    office_element_ptr empty;
    create_numbers(state, elm, empty);
	root_elm->add_child_element(elm); 

	office_element_ptr elm_text;
	create_element(L"number", L"text", elm_text, odf_context_);
	number_text* number_text_ = dynamic_cast<number_text*>(elm_text.get());
	if (number_text_)number_text_->add_text(L"%"); 	

	root_elm->add_child_element(elm_text);
	styles_elments.push_back(elm_text);
}

void odf_number_styles_context::create_currency_style(number_format_state & state, office_element_ptr & root_elm)
{
	create_element(L"number", L"currency-style", root_elm, odf_context_);
	{
		int res4 = (int)state.format_code[0].rfind(L"]");
		// The '[' that opens the last bracketed token: a literal '[' after it
		// (escaped or quoted text) would make the erase range below run backwards.
		int res1 = (int)state.format_code[0].rfind(L"[", res4 >= 0 ? (size_t)res4 : std::wstring::npos);
        int res2 = (int)state.format_code[0].rfind(L"#");
        int res3 = (int)state.format_code[0].rfind(L"0");

		if (res1 >= 0 && res4 >= 0)
		{
			state.format_code[0].erase(state.format_code[0].begin() + res1, state.format_code[0].begin() + res4 + 1);
			
			std::vector<std::wstring> tmp;
			boost::algorithm::split(tmp, state.format_code[0], boost::algorithm::is_any_of(L"\\"), boost::algorithm::token_compress_on);
			for (size_t i = 0; i < tmp.size(); ++i)
			{
				if (!tmp[i].empty())
				{
					state.format_code[0] = tmp[i];
					break;
				}
			}
		}
		std::wstring number_country, number_language;

		if (const language_codes::language_code* code = language_codes::find((unsigned int)state.language_code))
		{
			number_language = code->language;
			number_country = code->country;
		}
		//number_currency_style* currency_style_ = dynamic_cast<number_currency_style*>(root_elm.get());
		//if (currency_style_)
		//{
		//	if (false == number_country.empty())
		//	{
		//		currency_style_->common_data_style_attlist_.number_country_ = number_country;
		//	}
		//	if (number_language.length() > 0)
		//	{
		//		currency_style_->common_data_style_attlist_.number_language_ = number_language;
		//	}
		//}
		office_element_ptr elm_symbol;
		create_element(L"number", L"currency-symbol", elm_symbol, odf_context_);
		styles_elments.push_back(elm_symbol);

		number_currency_symbol* number_currency_symbol_ = dynamic_cast<number_currency_symbol*>(elm_symbol.get());
		if (number_currency_symbol_)
		{
			if (false == number_country.empty())
			{
				number_currency_symbol_->number_country_ = number_country;
			}			
			if (number_language.length()>0)
			{
				number_currency_symbol_->number_language_ = number_language;
			}
			number_currency_symbol_->add_text(state.currency_str);
		}
///////////////////
		office_element_ptr elm_number;
        office_element_ptr empty;
        create_numbers(state, elm_number, empty);
//////////////////////////////////////////
		office_element_ptr elm_text;
		create_element(L"number", L"text", elm_text, odf_context_);
		number_text* number_text_ = dynamic_cast<number_text*>(elm_text.get());		
		if (number_text_) number_text_->add_text(L" "); 
		styles_elments.push_back(elm_text);
////////////////////////////////////////////
		if (res1 > res2 || res1 > res3)
		{
			root_elm->add_child_element(elm_number);  
			root_elm->add_child_element(elm_text);
			root_elm->add_child_element(elm_symbol);
		}
		else
		{
			root_elm->add_child_element(elm_symbol);
			root_elm->add_child_element(elm_text);
			root_elm->add_child_element(elm_number);  
		}
	}
}

namespace
{
// One part of a date or time format code.
struct date_time_token
{
	enum type_t { text, year, month, day, hours, minutes, seconds, am_pm };

	type_t type;
	size_t length;			// letters of the field
	std::wstring value;		// text
	int decimals;			// seconds: 00.000
	bool elapsed;			// [h]: not limited to one day
	bool padding;			// _: a space as wide as the next character
	bool literal;			// quoted or escaped text
};

// U+4E0A U+5348 / U+4E0B U+5348 outside "..." is Excel's Chinese AM/PM marker (the built-in formats 55 and 56 for
// zh-cn start with it). It becomes ""AM/PM"": the empty quotes keep AM and PM apart from letters next to them
// (PMh would be one run of letters) and show nothing.
std::wstring cjk_am_pm_marker(const std::wstring& code)
{
	static const std::wstring marker = L"\u4e0a\u5348/\u4e0b\u5348";
	std::wstring out;
	bool in_quotes = false;
	for (size_t i = 0; i < code.size(); ++i)
	{
		const wchar_t c = code[i];
		if (c == L'"')
			in_quotes = !in_quotes;
		else if (!in_quotes && (c == L'\\' || c == L'_' || c == L'*') && i + 1 < code.size())
		{
			out += c;
			out += code[++i];
			continue;
		}
		else if (!in_quotes && code.compare(i, marker.size(), marker) == 0)
		{
			out += L"\"\"AM/PM\"\"";
			i += marker.size() - 1;
			continue;
		}
		out += c;
	}
	return out;
}

// Splits one section of an Excel format code: quoted and escaped text is never a field, and "m" is minutes
// only after hours or before seconds.
std::vector<date_time_token> split_date_time_format(const std::wstring & code, bool field_picture = false)
{
	std::vector<date_time_token> result;
	if (XmlUtils::GetLower(code) == L"general") return result;

	const std::wstring marked_code = cjk_am_pm_marker(code);
	const size_t length = marked_code.length();

	const auto add_text = [&result](const std::wstring & value, bool merge = false, bool literal = false)
	{
		if (value.empty()) return;
		if (merge && false == result.empty() && result.back().type == date_time_token::text &&
			(result.back().padding || result.back().literal == literal))
			result.back().value += value;
		else
			result.push_back({ date_time_token::text, 0, value, 0, false, false, literal });
	};
	bool escaped_run = false;

	for (size_t i = 0; i < length;)
	{
		const wchar_t c = marked_code[i];
		if (c == L'"')
		{
			const size_t end = marked_code.find(L'"', i + 1);
			const std::wstring quoted = marked_code.substr(i + 1, end == std::wstring::npos ? end : end - i - 1);
			if (false == result.empty() && result.back().type == date_time_token::text &&
				false == result.back().padding &&
				false == quoted.empty() && quoted[0] != L' ' && quoted.find(L' ') != std::wstring::npos &&
				result.back().value.find_first_not_of(L" :.,-") == std::wstring::npos)
				result.pop_back();
			add_text(quoted, true, true);
			i = end == std::wstring::npos ? length : end + 1;
			continue;
		}
		if (c == L'\\')
		{
			if (i + 1 < length) add_text(marked_code.substr(i + 1, 1), escaped_run, true);
			escaped_run = true;
			i += 2;
			continue;
		}
		if (c == L'_' || c == L'*')
		{// a space as wide as the next character, or a filler
			if (c == L'_')
			{
				add_text(L" ");
				if (false == result.empty()) result.back().padding = true;
			}
			escaped_run = false;
			i += 2;
			continue;
		}
		escaped_run = false;
		if (c == L'[')
		{// [h] and [mm] are elapsed time; locales, colors and conditions are not text
			const size_t end = marked_code.find(L']', i);
			if (end == std::wstring::npos) break;
			const std::wstring inside = marked_code.substr(i + 1, end - i - 1);
			if (inside.length() > 1 && inside[0] == L'$' && inside[1] != L'-') add_text(inside.substr(1, inside.find(L'-') == std::wstring::npos ? std::wstring::npos : inside.find(L'-') - 1));
			if (false == inside.empty() && inside.find_first_not_of(L"hH") == std::wstring::npos)
				result.push_back({ date_time_token::hours, inside.length(), L"", 0, true, false, false });
			else if (false == inside.empty() && inside.find_first_not_of(L"mM") == std::wstring::npos)
				result.push_back({ date_time_token::minutes, inside.length(), L"", 0, true, false, false });
			else if (false == inside.empty() && inside.find_first_not_of(L"sS") == std::wstring::npos)
				result.push_back({ date_time_token::seconds, inside.length(), L"", 0, true, false, false });
			i = end + 1;
			continue;
		}
		const std::wstring next = XmlUtils::GetLower(marked_code.substr(i, 5));
		if (next == L"am/pm")
		{
			result.push_back({ date_time_token::am_pm, 0, L"", 0, false, false, false });
			i += 5;
			continue;
		}
		if (next.substr(0, 3) == L"a/p")
		{// Excel's A/P marker is written as its three texts, not as an AM/PM field.
			add_text(marked_code.substr(i, 1), false, false);
			add_text(L"/", false, false);
			add_text(marked_code.substr(i + 2, 1), false, false);
			i += 3;
			continue;
		}
		const wchar_t lower = next[0];
		size_t count = 1;
		while (i + count < length && XmlUtils::GetLower(marked_code.substr(i + count, 1))[0] == lower) count++;

		if (c == L'0' || c == L'#' || c == L'?')
		{// a number, not a date (the fraction of the seconds is read below)
			result.clear();
			return result;
		}
		date_time_token token = { date_time_token::text, count, L"", 0, false, false, false };
		switch (lower)
		{
			case L'y': case L'e':	token.type = date_time_token::year;		if (lower == L'e') token.length = 4; break;
			case L'm':
				// A Word field picture decides by case: M is the month, m the minutes.
				token.type = field_picture && c == L'm' ? date_time_token::minutes : date_time_token::month;
				break;
			case L'd':				token.type = date_time_token::day;		break;
			case L'h':				token.type = date_time_token::hours;	break;
			case L's':				token.type = date_time_token::seconds;	break;
			case L'a':// day of week in Japanese and Chinese formats
				if (count > 2)		token.type = date_time_token::day;
				break;
			default: break;
		}
		if (token.type == date_time_token::text)
		{
			// the fraction of the seconds: ss.000
			if (c == L'.' && false == result.empty() && result.back().type == date_time_token::seconds && i + 1 < length && marked_code[i + 1] == L'0')
			{
				size_t zeros = 1;
				while (i + 1 + zeros < length && marked_code[i + 1 + zeros] == L'0') zeros++;
				result.back().decimals = (int)zeros;
				i += 1 + zeros;
				continue;
			}
			if (c != L'@' && c != L';') add_text(marked_code.substr(i, count), true, false);
		}
		else
		{
			result.push_back(token);
		}
		i += count;
	}

	// minutes or month
	for (size_t i = 0; i < result.size(); i++)
	{
		if (result[i].type != date_time_token::month || result[i].length > 2) continue;

		size_t previous = i, following = i + 1;
		while (previous > 0 && result[previous - 1].type == date_time_token::text) previous--;
		while (following < result.size() && result[following].type == date_time_token::text) following++;

		if ((previous > 0 && result[previous - 1].type == date_time_token::hours) ||
			(following < result.size() && result[following].type == date_time_token::seconds))
		{
			result[i].type = date_time_token::minutes;
		}
	}
	return result;
}
}

bool append_date_time_elements(const std::wstring & format_code, office_element_ptr & root_elm,
	odf_conversion_context * odf_context_, std::vector<office_element_ptr> & styles_elments,
	bool field_picture = false)
{
	const std::vector<date_time_token> tokens = split_date_time_format(format_code, field_picture);
	bool elapsed = false;

	for (size_t i = 0; i < tokens.size(); i++)
	{
		const date_time_token & token = tokens[i];
		if (token.elapsed) elapsed = true;
		const std::wstring style = token.length == 1 ? L"short" : L"long";
		office_element_ptr elm;

		switch (token.type)
		{
			case date_time_token::text:
			{
			create_element(L"number", L"text", elm, odf_context_);
				number_text* text = dynamic_cast<number_text*>(elm.get());
				if (text) text->add_text(token.value);
			}break;
			case date_time_token::year:
			{
			create_element(L"number", L"year", elm, odf_context_);
				number_year* year = dynamic_cast<number_year*>(elm.get());
				if (year) year->number_style_ = token.length < 3 ? L"short" : L"long";
			}break;
			case date_time_token::month:
			{
			create_element(L"number", L"month", elm, odf_context_);
				number_month* month = dynamic_cast<number_month*>(elm.get());
				if (month)
				{
					if (token.length > 2) month->number_textual_ = true;
					month->number_style_ = (token.length == 2 || token.length == 4) ? L"long" : L"short";
				}
			}break;
			case date_time_token::day:
			{
				if (token.length < 3)
				{
				create_element(L"number", L"day", elm, odf_context_);
					number_day* day = dynamic_cast<number_day*>(elm.get());
					if (day) day->number_style_ = style;
				}
				else
				{
				create_element(L"number", L"day-of-week", elm, odf_context_);
					number_day_of_week* day = dynamic_cast<number_day_of_week*>(elm.get());
					if (day) day->number_style_ = token.length == 3 ? L"short" : L"long";
				}
			}break;
			case date_time_token::hours:
			{
			create_element(L"number", L"hours", elm, odf_context_);
				number_hours* hours = dynamic_cast<number_hours*>(elm.get());
				if (hours) hours->number_style_ = style;
			}break;
			case date_time_token::minutes:
			{
			create_element(L"number", L"minutes", elm, odf_context_);
				number_minutes* minutes = dynamic_cast<number_minutes*>(elm.get());
				if (minutes) minutes->number_style_ = style;
			}break;
			case date_time_token::seconds:
			{
			create_element(L"number", L"seconds", elm, odf_context_);
				number_seconds* seconds = dynamic_cast<number_seconds*>(elm.get());
				if (seconds)
				{
					seconds->number_style_ = style;
					if (token.decimals > 0) seconds->number_decimal_places_ = token.decimals;
				}
			}break;
			case date_time_token::am_pm:
			{
			create_element(L"number", L"am-pm", elm, odf_context_);
			}break;
		}
		if (elm)
		{
			root_elm->add_child_element(elm);
			styles_elments.push_back(elm);
		}
	}
	return elapsed;
}

void odf_number_styles_context::create_date_style(number_format_state & state, office_element_ptr & root_elm)
{
	create_element(L"number", L"date-style", root_elm, odf_context_);
	number_date_style *date_ = dynamic_cast<number_date_style*>(root_elm.get());

	std::wstring number_country, number_language;

	if (const language_codes::language_code* code = language_codes::find((unsigned int)state.language_code))
	{
		number_language = code->language;
		number_country = code->country;
	}
	if (false == number_country.empty())
	{
		date_->common_data_style_attlist_.number_country_ = number_country;
	}
	if (number_language.length() > 0)
	{
		date_->common_data_style_attlist_.number_language_ = number_language;
	}
	if (append_date_time_elements(state.format_code[0], root_elm, odf_context_, styles_elments, state.field_picture) &&
		date_) date_->number_truncate_on_overflow_ = false;
}

void odf_number_styles_context::create_time_style(number_format_state & state, office_element_ptr & root_elm)
{
	create_element(L"number", L"time-style", root_elm, odf_context_);
	
	number_time_style* time = dynamic_cast<number_time_style*>(root_elm.get());
	if (append_date_time_elements(state.format_code[0], root_elm, odf_context_, styles_elments, state.field_picture) &&
		time) time->number_truncate_on_overflow_ = false;
}

void odf_number_styles_context::create_boolean_style(number_format_state & state, office_element_ptr & root_elm)
{
	create_element(L"number", L"boolean-style", root_elm, odf_context_);
}

void odf_number_styles_context::create_text_style(number_format_state & state, office_element_ptr & root_elm)
{
	create_element(L"number", L"text-style", root_elm, odf_context_);
}
static std::wstring replace_unwanted(boost::wsmatch const & what)
{
	return L"";
}

// mmmm, yyyy, dddd: a date format with only one date part. The token classifier below would accept it, but this
// also keeps upstream's refusal of colors, conditions and other unsupported brackets around a single date part.
static bool single_date_part(const std::wstring & code)
{
	static const std::wstring rejected(L"0#?%@[]()^");
	size_t parts = 0;
	wchar_t part = 0;
	bool literal = false;
	for (size_t i = 0; i < code.size(); ++i)
	{
		const wchar_t c = code[i];
		if (c == L'"' || c == L'\\')
		{
			const size_t end = c == L'"' ? code.find(L'"', i + 1) : i + 1;
			if (end == std::wstring::npos || end >= code.size())
				return false;
			i = end;
			part = 0;
			literal = true;
			continue;
		}
		const wchar_t lower = (c >= L'A' && c <= L'Z') ? (wchar_t)(c - L'A' + L'a') : c;
		const bool latin = lower >= L'a' && lower <= L'z';
		if (c == L';')	break;

		if (lower == L'm' || lower == L'd' || lower == L'y')
		{
			if (lower != part)
				++parts;
			part = lower;
			continue;
		}
		part = 0;
		if (parts == 0 && !literal && c == L'[' && i + 1 < code.size() && code[i + 1] == L'$')
		{
			const size_t close = code.find_first_of(L"]\"", i + 2);
			if (close == std::wstring::npos || code[close] == L'"')
				return false;
			i = close;
			continue;
		}
		if ((parts == 0 && !literal) || latin || std::wstring::npos != rejected.find(c))
			return false;
	}
	return parts == 1;
}

void odf_number_styles_context::detect_format(number_format_state & state)
{
	if (state.ods_type != office_value_type::Custom) return;
	if (state.format_code.empty()) return;


	boost::wregex re_unwanted(L"(\\\\.{1})");
	
	std::wstring strFormatCode = boost::regex_replace(state.format_code[0], re_unwanted, &replace_unwanted,	boost::match_any | boost::format_all);

	// The locale suffix is optional, e.g. [$€] and [$€-407]. Searched by hand: a regex rescans the rest of the code
	// for every unclosed "[$" and gives up on long codes.
	std::vector<std::wstring> result;
	std::wstring tmp;

	size_t token_start = strFormatCode.find(L"[$");
	if (token_start != std::wstring::npos)
	{
		size_t token_end = strFormatCode.find(L']', token_start + 2);
		if (token_end != std::wstring::npos)
			result.push_back(strFormatCode.substr(token_start, token_end - token_start + 1));
	}

	if (result.size() > 0)
	{//split Currency String
		tmp = result[0].substr(1, result[0].size() - 2);
		size_t sep = tmp.find(L"-");
		if (sep != std::wstring::npos)
		{
			state.currency_str = tmp.substr(1, sep - 1);
			
			try
			{
				std::wstringstream ss;
				ss << std::hex << tmp.substr(sep + 1);
				ss >> state.language_code;
			}
			catch (...) {}
		}
		else
		{
			state.currency_str = tmp.substr(1);
		}
		if (false == state.currency_str.empty())
		{
			size_t pos_digit = (std::min)(strFormatCode.find(L"0"), strFormatCode.find(L"#"));
			size_t pos_currency = strFormatCode.find(state.currency_str);

			if (pos_digit != std::wstring::npos) state.currency_pos = pos_digit < pos_currency ? 1 : 2;
		}
		XmlUtils::replace_all(strFormatCode, result[0], L"");
	}

	if (state.format_code.size() > 0) //any
	{
		const bool field_picture_minutes = state.field_picture &&
			std::wstring::npos != state.format_code[0].find(L'm');
		if (!field_picture_minutes && state.language_code != 0xF800 && state.language_code != 0xF400 &&
			single_date_part(state.format_code[0]))
		{
			state.ods_type = office_value_type::Date;
			return;
		}

		bool date = false, time = false;
		size_t date_parts = 0;
		const std::vector<date_time_token> tokens = split_date_time_format(state.format_code[0], state.field_picture);
		for (size_t i = 0; i < tokens.size(); i++)
		{
			switch (tokens[i].type)
			{
				case date_time_token::year: case date_time_token::month: case date_time_token::day:
					date = true;
					++date_parts;
					break;
				case date_time_token::hours: case date_time_token::minutes: case date_time_token::seconds:	time = true; break;
				default: break;
			}
		}
		if (date || time)
		{
			// A single date part is accepted only by single_date_part(); unsupported locales, colors and malformed
			// quotes must not fall back to the token classifier and become a date style.
			const bool system_date_or_time_locale = 0xF800 == state.language_code || 0xF400 == state.language_code;
			if (date && !time && 1 == date_parts &&
				(system_date_or_time_locale || false == single_date_part(state.format_code[0])))
				return;
			state.ods_type = date ? (time ? office_value_type::DateTime : office_value_type::Date) : office_value_type::Time;
			return;
		}
		if (!state.currency_str.empty() && state.language_code != 0xF400 && state.language_code != 0xF800)
		{
			state.ods_type = office_value_type::Currency;
			return;
		}
		if (std::wstring::npos != strFormatCode.find(L"%"))
		{
			state.ods_type = office_value_type::Percentage;
			return;
		}
		if (std::wstring::npos != strFormatCode.find(L"#") ||
			std::wstring::npos != strFormatCode.find(L"?") ||
			std::wstring::npos != strFormatCode.find(L"0"))
		{
			state.ods_type = office_value_type::Float;
			return;
		}
	}
}
}
}
