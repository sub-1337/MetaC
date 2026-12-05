#pragma once
//#include <spdlog/spdlog.h>
#include <string>
#include <vector>
#include <any>
#include <iostream>

namespace mc
{
	enum class token_type
	{
		none,
		teminalNamed,
		set,		// =
		colon,		// :
		semicolon,	// ;
		object,

		constant,

		open_bracket_round,
		close_bracket_round,

		open_braket_square,
		close_braket_square,

		open_braket_qurly,
		close_braket_qurly,

		quotes_single,
		quotes_double
	};
	enum class terminal_type
	{
		none,
		let
	};
	using str = std::string;
	using num = long long;
	struct token
	{
		token_type type = token_type::none;
		terminal_type terminalType = terminal_type::none;
		std::any value;
		template<class T>
		void setValue(/*token_type t,*/ T val)
		{
			//type = t,
			value = val;
		}
		template<class T>
		T getValue() const
		{
			return std::any_cast<T>(value);
		}
	};
	using token_stream = std::vector<token>;

	class lexer
	{
	private:
		bool isSpace(str ch)
		{
			if (ch == " " || ch == "\t" || ch == "[END]")
				return true;
			else
				return false;
		}
		bool isTerminal(str s)
		{
			if (s == "let")
				return true;
			else
				return false;
		}
		terminal_type parseTerminal(str s)
		{
			if (s == "let")
				return terminal_type::let;
			else
				return terminal_type::none;
		}
		bool isSpecial(str s)
		{
			if (s == "[" || s == "]" || s == ";")
				return true;
		}
		std::vector<str> split(str s, str delimiter) {
			std::vector<str> result;
			size_t pos;

			while ((pos = s.find(delimiter)) != str::npos) {
				result.push_back(s.substr(0, pos));
				s.erase(0, pos + 1);
			}

			result.push_back(s);
			return result;
		}
	public:
		token_stream parse(const std::string& src);
	};
}
