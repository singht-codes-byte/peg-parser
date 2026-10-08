/*
 * peg_terminal.cpp
 *
 *  Created on: Oct 20, 2016
 *      Author: singhtaj
 */

#include <iostream>
#include <sstream>
#include <string.h>
#include <iomanip>

#include "peg_terminal.h"
#include "peg_context.h"

peg_terminal::peg_terminal(const char* nm, const char *t) : peg_base(nm), term(t)
{
	len = term.length();
}

int peg_terminal::process(peg_context *ctxt)
{
	char in_ch;
	bool success = false;

	std::cout << "<term name=\"" << name << "\" rule=\"" << term << "\">";

	if (term[0] == '[')	//range characters
	{
		if(term[term.length()-1] == ']')
		{
			int i;
			in_ch = ctxt->read_char();

			i = 1;
			while (term[i] != ']')
			{
				if (term[i+1] == '-')
				{
					if ((in_ch >= term[i]) && (in_ch <= term[i+2]))
					{
						success = true;
						break;
					}
					i = i + 3;
				}
				else if(term[i] == in_ch)
				{
					success = true;
					break;
				}
				else
				{
					i++;
				}
			}
		}
	}
	else if(term[0] == '.') //any character
	{
		in_ch = ctxt->read_char();
		success = true;
	}
	else if(term[0] == '\0')	//epsilon (eps), it does not consume anything, it always succeed
	{
		success = true;
	}
	else
	{
		char *in_str = ctxt->read_input(len);
		if (NULL != in_str)
		{
			//if (term.compare(0, len, in_str ) == 0)
			if (strncmp(term.c_str(), in_str, len) == 0)
			{
				success = true;
			}
		}
	}
#if 0
	if ((success) && (hndl))
	{
		hndl->handler(name, term.c_str());
	}
#endif
	if(success)
		std::cout <<" PASS ";
	else
		std::cout <<" FAIL ";
	std::cout << "</term>" << std::endl;
	if (success)
	{
		//std::cout << " ";
		return 0;
	}
	else
	{
		//std::cout << "# ";
		return -1;
	}
}

void peg_terminal::display_rule(void)
{
	std::stringstream oss;
	oss << std::setw(peg_base::fmwidth) << std::left << name << std::setw(0) << " <- '" << term << "'" << std::endl;
	std::cout << oss.str();

	setDisplayed(true);
}




