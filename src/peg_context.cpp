/*
 * peg_context.cpp
 *
 *  Created on: Oct 19, 2016
 *      Author: singhtaj
 */
#include <iostream>
#include <string.h>
#include "peg_context.h"

peg_context::peg_context()
{
	input_str = NULL;
	input_offset = 0;
	input_len = 0;
}

peg_context::~peg_context()
{
	if (input_str)
		delete [] input_str;
}

int peg_context::set_input(char *inp_str, int len)
{
	input_str = new char [len+1];
	strncpy(input_str, inp_str, len);
	input_str[len] = '\0';
	input_len = len;
	input_offset = 0;

	return 0;
}

char * peg_context::read_input(int num_char)
{
	char *ret;
	if ((input_offset + num_char) > input_len)
		return NULL;
	ret = &input_str[input_offset];

	input_offset += num_char;
	return ret;
}

char peg_context::read_char()
{
	if (input_offset < input_len)
		return input_str[input_offset++];
	else
		return '\0';
}

int peg_context::get_input_offset(void)
{
	return input_offset;
}

std::string peg_context::get_last_processed_string(int last_unprocessed_offset)
{
	std::string res;
	int i;

	if ((last_unprocessed_offset-2) >= 0)
		res.push_back(input_str[last_unprocessed_offset-2]);
	if ((last_unprocessed_offset-1) >= 0)
		res.push_back(input_str[last_unprocessed_offset-1]);

	res.push_back('/');res.push_back('*');
	for(i = last_unprocessed_offset; i < input_offset; i++)
		res.push_back(input_str[i]);
	res.push_back('*');res.push_back('/');

	if (i < input_len)
		res.push_back(input_str[i++]);
	if (i < input_len)
		res.push_back(input_str[i++]);
	return res;
}

int peg_context::backtracks_input(int prev_offset)
{
	input_offset = prev_offset;
	return 0;
}

void peg_context::handler(char *name, const char *value)
{
	std::cout << name << "=" << value << std::endl;
}

void peg_context::print_input(void)
{
	std::cout << "input: " << input_str << std::endl;
}
#if 0
int peg_context::set_result(std::string res)
{
	output_list.push_back(res);

	return 0;
}

int peg_context::display_result(void)
{
	std::vector<std::string>::iterator it;
	std::cout << std::endl <<"***************RESULT*****************"<<std::endl;
	for (it = output_list.begin(); it < output_list.end(); it++)
		std::cout << *it << std::endl;

	if (input_offset == input_len)
		std::cout << "SUCCESS" << std::endl;
	else
		std::cout << "**Unprocessed " << &input_str[input_offset] << " " << std::endl;
	return 0;
}
#endif
