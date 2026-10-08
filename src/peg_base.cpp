/*
 * peg_base.cpp
 *
 *  Created on: Oct 19, 2016
 *      Author: singhtaj
 */
#include <string.h>
#include "peg_base.h"
#include "peg_res_handler.h"

const int peg_base::fmwidth = 15;

peg_base::peg_base(const char* nm)
{
	bDisplayed = false;
	memset(name, 0, sizeof(name));
	strncpy(name, nm, sizeof(name)-1);
	hndl = NULL;
}

