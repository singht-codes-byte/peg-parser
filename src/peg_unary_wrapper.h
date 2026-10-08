/*
 * peg_unary_wrapper.h
 *
 *  Created on: Oct 22, 2016
 *      Author: singhtaj
 */

#ifndef SRC_PEG_UNARY_WRAPPER_H_
#define SRC_PEG_UNARY_WRAPPER_H_

#include <string>

class peg_base;
class peg_context;

enum e_peg_suffix_prefix
{
	PEG_NONE,
	PEG_ONE_OR_MORE,
	PEG_OPTIONAL,
	PEG_ZERO_OR_MORE,
	PEG_AND_PREDICATE,
	PEG_NOT_PREDICATE
};

class peg_unary_wrapper
{
	class peg_base *peg;
	enum e_peg_suffix_prefix peg_unary;
public:
	peg_unary_wrapper(peg_base *pg, char sp);
	std::string getPegSuffixPrefixName(void);

	int process_zero_or_more(peg_context *ctxt);
	int process_one_or_more(peg_context *ctxt);
	int process_optional(peg_context *ctxt);
	int process_and_predicate(peg_context *ctxt);
	int process_not_predicate(peg_context *ctxt);

	int execute_peg(peg_context *ctxt);

	void display_rule(void);
	bool isDisplayed();

};



#endif /* SRC_PEG_UNARY_WRAPPER_H_ */
