/*
 * peg_res_handler.h
 *
 *  Created on: Oct 24, 2016
 *      Author: singhtaj
 */

#ifndef SRC_PEG_RES_HANDLER_H_
#define SRC_PEG_RES_HANDLER_H_

class peg_res_handler
{
public:
	virtual void handler(char *name, const char *value);
};



#endif /* SRC_PEG_RES_HANDLER_H_ */
