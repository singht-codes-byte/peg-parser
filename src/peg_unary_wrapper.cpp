/*
 * peg_unary_wrapper.cpp
 *
 *  Created on: Oct 22, 2016
 *      Author: singhtaj
 */

#include "peg_unary_wrapper.h"
#include "peg_context.h"
#include "peg_base.h"

peg_unary_wrapper::peg_unary_wrapper(peg_base *pg, char sp)
{
	peg = pg;
	switch(sp)
	{
	case '*':
		peg_unary = PEG_ZERO_OR_MORE;
		break;
	case '+':
		peg_unary = PEG_ONE_OR_MORE;
		break;
	case '?':
		peg_unary = PEG_OPTIONAL;
		break;
	case '&':
		peg_unary = PEG_AND_PREDICATE;
		break;
	case '!':
		peg_unary = PEG_NOT_PREDICATE;
		break;
	default:
		peg_unary = PEG_NONE;
	}
}

int peg_unary_wrapper::process_zero_or_more(peg_context *ctxt)
{
	int last_offset = ctxt->get_input_offset();

	while(peg->process(ctxt) == 0)
	{
		last_offset = ctxt->get_input_offset();
	}
	//backtrack last instance because it has failed
	ctxt->backtracks_input(last_offset);

	//its always success
	return 0;
}

int peg_unary_wrapper::process_one_or_more(peg_context *ctxt)
{
	bool success = false;
	int last_offset = ctxt->get_input_offset();

	if(peg->process(ctxt) == 0)
	{
		success = true;

		last_offset = ctxt->get_input_offset();
		//eat up if extra peg matches
		while(peg->process(ctxt) == 0)
		{
			last_offset = ctxt->get_input_offset();
		}
		//backtrack last instance because it has failed
		ctxt->backtracks_input(last_offset);
	}
	else
	{
		ctxt->backtracks_input(last_offset);
	}

	if (success)
		return 0;
	return -1;
}

int peg_unary_wrapper::process_optional(peg_context *ctxt)
{
	int last_offset = ctxt->get_input_offset();

	if (peg->process(ctxt) != 0)
	{
		//backtrack only when it fails
		ctxt->backtracks_input(last_offset);
	}
	//always success because its optional
	return 0;
}

int peg_unary_wrapper::process_and_predicate(peg_context *ctxt)
{
	bool success = false;
	int last_offset = ctxt->get_input_offset();

	//if this rule is true
	if (peg->process(ctxt) == 0)
	{
		success = true;
	}
	ctxt->backtracks_input(last_offset);

	if (success)
		return 0;
	return -1;

}

int peg_unary_wrapper::process_not_predicate(peg_context *ctxt)
{
	bool success = false;
	int last_offset = ctxt->get_input_offset();

	//if this rule is false
	if (peg->process(ctxt) != 0)
	{
		success = true;
	}
	ctxt->backtracks_input(last_offset);

	if (success)
		return 0;
	return -1;

}

int peg_unary_wrapper::execute_peg(peg_context *ctxt)
{
	if (PEG_ONE_OR_MORE == peg_unary)
		return process_one_or_more(ctxt);
	else if (PEG_ZERO_OR_MORE == peg_unary)
		return process_zero_or_more(ctxt);
	else if (PEG_OPTIONAL == peg_unary)
		return process_optional(ctxt);
	else if (PEG_NOT_PREDICATE == peg_unary)
		return process_not_predicate(ctxt);
	else if (PEG_AND_PREDICATE == peg_unary)
		return process_and_predicate(ctxt);
	else
		return peg->process(ctxt);
}

std::string peg_unary_wrapper::getPegSuffixPrefixName(void)
{
	std::string out;

	if (PEG_ONE_OR_MORE == peg_unary)
	{ out += peg->getName(); out += '+'; }
	else if (PEG_ZERO_OR_MORE == peg_unary)
	{ out += peg->getName(); out += '*'; }
	else if (PEG_OPTIONAL == peg_unary)
	{ out += peg->getName(); out += '?'; }
	else if (PEG_AND_PREDICATE == peg_unary)
	{ out += '&'; out += peg->getName(); }
	else if (PEG_NOT_PREDICATE == peg_unary)
	{ out += '!'; out += peg->getName(); }
	else
		out += peg->getName();

	return out;
}

void peg_unary_wrapper::display_rule(void)
{
	return peg->display_rule();
}

bool peg_unary_wrapper::isDisplayed()
{
	return peg->isDisplayed();
}
