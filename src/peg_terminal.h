/*
 * peg_terminal.h
 *
 *  Created on: Oct 20, 2016
 *      Author: singhtaj
 */

#ifndef SRC_PEG_TERMINAL_H_
#define SRC_PEG_TERMINAL_H_

#include <string>

#include "peg_base.h"

class peg_terminal: public peg_base
{
	std::string term;
	int len;
public:
	peg_terminal(const char *nm, const char *t);
	virtual int process(peg_context *ctxt);
	virtual void display_rule(void);
};




#endif /* SRC_PEG_TERMINAL_H_ */
