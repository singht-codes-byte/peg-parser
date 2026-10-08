/*
 * peg_res_handler.cpp
 *
 *  Created on: Oct 24, 2016
 *      Author: singhtaj
 */

#include <iostream>
#include "peg_res_handler.h"

void peg_res_handler::handler(char* name, const char* value)
{
	std::cout << name << "," << value << std::endl;
}


