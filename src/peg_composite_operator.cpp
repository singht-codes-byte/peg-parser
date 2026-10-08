/*
 * peg_composite_operator.cpp
 *
 *  Created on: Oct 20, 2016
 *      Author: singhtaj
 */

#include <iostream>
#include <sstream>
#include <string.h>
#include <iomanip>

#include "peg_composite_operator.h"
#include "peg_context.h"

peg_composite_operator::peg_composite_operator(const char* nm) : peg_base(nm)
{
	rec_call_count = 0;
}

int peg_composite_operator::process(peg_context *ctxt)
{
	return 0;
}

void peg_composite_operator::add_peg(peg_base* peg, char unary)
{
	peg_list.push_back(new peg_unary_wrapper(peg, unary));
}

void peg_composite_operator::display_rule(void)
{
	std::vector<peg_unary_wrapper *>::iterator it;
	for(it = peg_list.begin(); it < peg_list.end(); it++)
	{
		if (!(*it)->isDisplayed())
		{
			(*it)->display_rule();
		}
	}
}


int peg_sequence::process(peg_context *ctxt)
{
	std::vector<peg_unary_wrapper *>::iterator it;
	bool success = true;
	int last_offset = ctxt->get_input_offset();
	std::stringstream oss;

	int call_counter = rec_call_count++;
	std::cout << "<seq name=\"" << name << "\" ind=\"" << call_counter << "\" type=\"and\"" << ">" << std::endl;

	for(it = peg_list.begin(); it < peg_list.end(); it++)
	{
		if ((*it)->execute_peg(ctxt) != 0)
		{
			success = false;
			break;
		}
	}
	std::cout << "<result>" ;
	if (success)
		std::cout << ctxt->get_last_processed_string(last_offset) << " ";
	else
		std::cout << " FAIL ";
	std::cout << "</result>" << std::endl;
	std::cout << "</seq>"<<std::endl;

	if ((success)/* && (hndl)*/)
	{
		//hndl->handler(name, ctxt->get_last_processed_string(last_offset).c_str());
		return 0;
	}

	ctxt->backtracks_input(last_offset);
	return -1;
}

void peg_sequence::display_rule(void)
{
	std::vector<peg_unary_wrapper *>::iterator it;
	std::stringstream oss;

	oss << std::setw(peg_base::fmwidth) << std::left << name << std::setw(0) << " <- ";
	for(it = peg_list.begin(); it < peg_list.end(); it++)
	{
		oss << (*it)->getPegSuffixPrefixName() << " ";
	}

	std::cout << oss.str() << std::endl;

	setDisplayed(true);
	peg_composite_operator::display_rule();
}

int peg_ordered_choice::process(peg_context *ctxt)
{
	std::vector<peg_unary_wrapper *>::iterator it;
	bool success = false;
	int last_offset;
	int call_counter = rec_call_count++;
	std::cout << "<seq name=\"" << name << "\" ind=\"" << call_counter << "\" type=\"or\"" << ">" << std::endl;

	for(it = peg_list.begin(); it < peg_list.end(); it++)
	{
		last_offset = ctxt->get_input_offset();
		if ((*it)->execute_peg(ctxt) == 0)
		{
			success = true;
			break;
		}
		else
		{
			ctxt->backtracks_input(last_offset);
		}
	}
	std::cout << "<result>" ;
	if (success)
		std::cout << ctxt->get_last_processed_string(last_offset) << " ";
	else
		std::cout << " FAIL ";
	std::cout << "</result>" << std::endl;
	std::cout << "</seq>"<<std::endl;


	if ((success)/* && (hndl)*/)
	{
		//hndl->handler(name, ctxt->get_last_processed_string(last_offset).c_str());
		return 0;
	}


	return -1;

}

void peg_ordered_choice::display_rule(void)
{
	std::vector<peg_unary_wrapper *>::iterator it;
	std::stringstream oss;

	oss << std::setw(peg_base::fmwidth) << std::left << name << std::setw(0) << " <- ";
	it = peg_list.begin();
	oss << (*it)->getPegSuffixPrefixName();
	it++;
	for(; it < peg_list.end(); it++)
	{
		oss << " / " << (*it)->getPegSuffixPrefixName();
	}
	std::cout << oss.str() << std::endl;

	setDisplayed(true);
	peg_composite_operator::display_rule();
}



