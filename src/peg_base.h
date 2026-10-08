/*
 * peg_base.h
 *
 *  Created on: Oct 19, 2016
 *      Author: singhtaj
 */

#ifndef SRC_PEG_BASE_H_
#define SRC_PEG_BASE_H_

class peg_context;
class peg_res_handler;
class peg_base
{
protected:
	char name[256];
	bool bDisplayed;
	peg_res_handler *hndl;
public:
	static const int fmwidth;

	peg_base(const char* nm);

	virtual int process(peg_context *ctxt) = 0;
	virtual void display_rule(void) = 0;
	bool isDisplayed() { return bDisplayed; }
	void setDisplayed(bool fl) { bDisplayed = fl; }
	char *getName() { return name; }
	void set_handler(peg_res_handler* h) { hndl = h; }
};

#if 0
class peg_and_predicate: public peg_base
{
public:
	virtual int process(peg_context *ctxt);
	virtual void display_rule(void);
};

class peg_not_predicate: public peg_base
{
public:
	virtual int process(peg_context *ctxt);
};
#endif
#endif /* SRC_PEG_BASE_H_ */
