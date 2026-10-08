/*
 * peg_context.h
 *
 *  Created on: Oct 19, 2016
 *      Author: singhtaj
 */

#ifndef SRC_PEG_CONTEXT_H_
#define SRC_PEG_CONTEXT_H_

#include <vector>
#include <string>
#include "peg_res_handler.h"

class peg_context : public peg_res_handler
{
	char *input_str;
	int input_offset;
	int input_len;
	std::vector<std::string> output_list;
public:
	peg_context();
	~peg_context();
	int set_input(char *inp_str, int len);
	char * read_input(int num_char);
	char read_char(void);
	int get_input_offset(void);
	std::string get_last_processed_string(int last_unprocessed_offset);
	int backtracks_input(int prev_offset);
#if 0
	int set_result(std::string res);
	int display_result(void);
#endif
	void handler(char *name, const char *value);
	void print_input(void);
};



#endif /* SRC_PEG_CONTEXT_H_ */
