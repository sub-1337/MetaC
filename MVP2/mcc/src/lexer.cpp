#include "lexer.h"
namespace mc
{
	token_stream lexer::parse(const std::string& src)
	{
		//spdlog::set_level(spdlog::level::debug);
		token_stream out;
		str buffer;

		for (int i = 0; i <= src.length(); i++)
		{
			token t;
			str it;
			if (i == src.length())
				it = "[END]";
			else
				it = str(1, src[i]);
			if (buffer.find(";") != str::npos)
			{
				auto a = split(buffer, ";");
				token_stream tstr = parse(a[0]);
				out.insert(out.end(), tstr.begin(), tstr.end());
				token tok;
				tok.type = token_type::semicolon;
				out.push_back(tok);
			}
			if (isSpace(it))
			{
				if (isTerminal(buffer))
				{
					t.type = token_type::teminalNamed;
					t.terminalType = parseTerminal(buffer);
					out.push_back(t);
				}
				else // non terminal
				{
					if (buffer == "=")
					{
						t.type = token_type::set;
						out.push_back(t);
					}
					else if (buffer == ";")
					{
						t.type = token_type::semicolon;
						out.push_back(t);
					}
					else // obj name
					{
						if (!isalpha(buffer[0]))
						{
							t.type = token_type::constant;
							t.setValue<str>(buffer);
							out.push_back(t);
						}
						else
						{
							t.type = token_type::object;
							t.setValue<str>(buffer);
							out.push_back(t);
						}
					}
				}
				buffer = "";
				continue;
			}
			else
			{
				buffer += it;
			}
		}
		return out;
	}
}
