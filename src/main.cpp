/*
 * main.cpp
 *
 *  Created on: Oct 19, 2016
 *      Author: singhtaj
 */
#include <iostream>
#include <string.h>
#include "peg_context.h"
#include "peg_composite_operator.h"
#include "peg_terminal.h"

using namespace std;

void run_rule(peg_base *start_expr, peg_context *ctxt);
void unit_test0();
void unit_test1();
void unit_test2();
void unit_test3();
void test_math_formulae();
void test_simple_math();
void test_c_func();

void run_rule(peg_base *start_expr, peg_context *ctxt)
{
	cout<<endl<<"****RUN RULE**************************"<<endl;
	ctxt->print_input();
	start_expr->set_handler(ctxt);
	start_expr->display_rule();
	start_expr->process(ctxt);
	//ctxt->display_result();
}

int main()
{
	unit_test0();
	unit_test1();
	unit_test2();
	unit_test3();
	test_simple_math();
	test_math_formulae();
	test_c_func();

	return 0;
}

void unit_test0()
{
	peg_context ctxt;
	char in_str[] = "bbbaaaa";

	ctxt.set_input(in_str, strlen(in_str));

	peg_terminal t1("t1", (const char *)"bbb");

	run_rule(&t1, &ctxt);
}

void unit_test1()
{
	peg_context ctxt;
	char in_str[] = "N@vtajinder";

	ctxt.set_input(in_str, strlen(in_str));

	peg_terminal t1("t1", (const char *)".");
	peg_terminal t2("t2", (const char *)"vtaj");
	peg_terminal valid_char("valid_char", (const char *)"[a-zA-Z0-9_]");

	peg_sequence seq1("seq1");
	seq1.add_peg(&valid_char);
	seq1.add_peg(&t1);
	seq1.add_peg(&t2);

	run_rule(&seq1, &ctxt);
}

void unit_test2()
{
	peg_context ctxt;
	char in_str[] = "navataj";

	ctxt.set_input(in_str, strlen(in_str));

	peg_terminal t1("t1", (const char *)"nav");
	peg_terminal t2("t2", (const char *)"taj");

	peg_sequence seq1("seq1");
	seq1.add_peg(&t1);
	seq1.add_peg(&t2);

	peg_ordered_choice seq2("seq2");
	seq2.add_peg(&seq1);
	seq2.add_peg(&t1);

	run_rule(&seq2, &ctxt);
}

void unit_test3()
{
	peg_context ctxt;
	char in_str[] = "bbbaaaa";

	ctxt.set_input(in_str, strlen(in_str));

	peg_terminal t1("t1", (const char *)"aa");
	peg_terminal t2("t2", (const char *)"b");

	peg_sequence seq1("seq1");
	seq1.add_peg(&t2, '*');
	seq1.add_peg(&t1, '+');

	run_rule(&seq1, &ctxt);
}

void test_math_formulae()
{
	peg_context ctxt;
	char in_str[] = "(1*(2+67))";

	ctxt.set_input(in_str, strlen(in_str));

	peg_sequence sum("sum");
	peg_sequence product("product");
	peg_sequence sum_product("sum_product");
	peg_ordered_choice value("value");
	peg_sequence product_value("product_value");
	peg_sequence seq("seq");

	peg_terminal sumsym("sumsym", (const char *)"[+]");
	peg_terminal productsym("productsym", (const char *)"[*/]");
	peg_terminal bbegin("bbegin", (const char *)"(");
	peg_terminal bend("bend", (const char *)")");
	peg_terminal digit("digit", (const char *)"[0-9]");

	sum.add_peg(&product);
	sum_product.add_peg(&sumsym);
	sum_product.add_peg(&product);
	sum.add_peg(&sum_product, '*');

	product.add_peg(&value);
	product_value.add_peg(&productsym);
	product_value.add_peg(&value);
	product.add_peg(&product_value, '*');

	seq.add_peg(&bbegin);
	seq.add_peg(&sum);
	seq.add_peg(&bend);
	value.add_peg(&digit, '+');
	value.add_peg(&seq);

	run_rule(&sum, &ctxt);
}

void test_simple_math()
{
	peg_context ctxt;
	char in_str[] = "(1*69)(2+67)(3+9986)";

	ctxt.set_input(in_str, strlen(in_str));

	peg_terminal digit("digit", (const char *)"[0-9]");
	peg_terminal bbegin("bbegin", (const char *)"(");
	peg_terminal bend("bend", (const char *)")");
	peg_terminal plus_d_m("plus_d_m", (const char *)"[+/*]");
	peg_terminal minussym("minussym", (const char *)"-");

	peg_ordered_choice mathsym("mathsym");
	mathsym.add_peg(&plus_d_m);
	mathsym.add_peg(&minussym);

	peg_sequence seq1("seq1");
	peg_ordered_choice expr_or_digit("expr_or_digit");

	expr_or_digit.add_peg(&seq1,'+');
	expr_or_digit.add_peg(&digit,'+');

	seq1.add_peg(&bbegin);
	seq1.add_peg(&digit, '+');
	seq1.add_peg(&mathsym);
	seq1.add_peg(&expr_or_digit);
	seq1.add_peg(&bend);

	run_rule(&seq1, &ctxt);

}

void test_c_func()
{
	peg_context ctxt;
	char in_str[] = "long func_add \t( int a, int b)\n"
					"{\n"
					"\tdo this;\n"
					"\tdo that;\n"
					"\treturn;\n"
					"}";
	ctxt.set_input(in_str, strlen(in_str));

	peg_terminal type_int("type_int", "int");
	peg_terminal type_long("type_long", "long");
	peg_terminal type_void("type_void", "void");
	peg_terminal letter_num("digit", "[a-zA-Z_0-9]");
	peg_terminal letter("letter", "[a-zA-Z]");
	peg_terminal pstart("pstart",  "(");
	peg_terminal pend("pend",  ")");
	peg_terminal cstart("cstart",  "{");
	peg_terminal cend("cend",  "}");
	peg_terminal white_space("white_space", "[\n\t ]");
	peg_terminal comma("comma", ",");
	peg_terminal semi_colon("semi_colon", ";");
	peg_terminal any_char("any_char", ".");

	peg_ordered_choice data_type("data_type");
	data_type.add_peg(&type_void);
	data_type.add_peg(&type_int);
	data_type.add_peg(&type_long);

	peg_sequence c_sym("c_sym");
	c_sym.add_peg(&letter, '+');
	c_sym.add_peg(&letter_num, '*');

	peg_sequence var_def("var_def");
	var_def.add_peg(&data_type);
	var_def.add_peg(&white_space, '+');
	var_def.add_peg(&c_sym);

	peg_sequence func_param_def("func_param_def");
	func_param_def.add_peg(&white_space, '*');
	func_param_def.add_peg(&comma);
	func_param_def.add_peg(&white_space, '*');
	func_param_def.add_peg(&var_def);

	peg_sequence body("body");
	body.add_peg(&cend, '!'); //not-predicate, if not cend
	body.add_peg(&any_char); //then take that character, rule is passed, else failed

	peg_sequence func_body("func_body");
	func_body.add_peg(&cstart);
	func_body.add_peg(&body, '*');
	func_body.add_peg(&cend);

	peg_sequence function_def("function_def");
	function_def.add_peg(&data_type);
	function_def.add_peg(&white_space, '+');
	function_def.add_peg(&c_sym);
	function_def.add_peg(&white_space, '*');
	function_def.add_peg(&pstart);
	function_def.add_peg(&white_space, '*');
	function_def.add_peg(&var_def, '?');
	function_def.add_peg(&func_param_def, '*');
	function_def.add_peg(&white_space, '*');
	function_def.add_peg(&pend);
	function_def.add_peg(&white_space, '*');
	function_def.add_peg(&func_body);

	run_rule(&function_def, &ctxt);
}
