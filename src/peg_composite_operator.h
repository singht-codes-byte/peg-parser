/*
 * peg_composite_operator.h
 *
 *  Created on: Oct 20, 2016
 *      Author: singhtaj
 */

#ifndef SRC_PEG_COMPOSITE_OPERATOR_H_
#define SRC_PEG_COMPOSITE_OPERATOR_H_

#include <vector>
#include "peg_base.h"
#include "peg_unary_wrapper.h"

class peg_composite_operator : public peg_base
{
protected:
	std::vector<peg_unary_wrapper*> peg_list;
	int rec_call_count;
public:
	peg_composite_operator(const char *nm);
	virtual int process(peg_context *ctxt);

	virtual void display_rule(void);
	void add_peg(peg_base* oper, char unary = '\0');

};


class peg_sequence: public peg_composite_operator
{
public:
	peg_sequence(const char *nm) : peg_composite_operator(nm) {}
	virtual int process(peg_context *ctxt);
	virtual void display_rule(void);
};

class peg_ordered_choice: public peg_composite_operator
{
public:
	peg_ordered_choice(const char *nm) : peg_composite_operator(nm) {}
	virtual int process(peg_context *ctxt);
	virtual void display_rule(void);
};




#endif /* SRC_PEG_COMPOSITE_OPERATOR_H_ */
