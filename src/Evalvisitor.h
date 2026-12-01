#pragma once
#include <functional>
#include <unordered_map>
#ifndef PYTHON_INTERPRETER_EVALVISITOR_H
#define PYTHON_INTERPRETER_EVALVISITOR_H


#include "Python3Parser.h"
#include "Python3ParserBaseVisitor.h"
#include "include/int2048.h"

#include <any>
#include <map>
#include <string>

class EvalVisitor : public Python3ParserBaseVisitor {
	// TODO: override all methods of Python3ParserBaseVisitor
	public:
		enum class kind { None, Bool, Int, Float, Str, Tuple};
		struct judge 
		{
			kind curkind = kind::None;
			bool is_none() const
			{
				return curkind == kind::None;
			}

			bool boolval = 0;
			sjtu::int2048 intval = 0;
			double realval = 0;
			std::string sval;
			std::vector<judge> tupleval;
			bool is_tuple() const
			{
				return curkind == kind::Tuple;
			}
			bool is_number_boolintfloat() const
			{
				if(curkind == kind::Bool) return 1;
				if(curkind == kind::Int) return 1;
				if(curkind == kind::Float) return 1;
				return 0;
			}

			judge()
			{
				
			}

			static judge none()
			{
				return judge();
			}
			static judge create_bool(bool v)
			{
				judge cur;
				cur.curkind = kind::Bool;
				cur.boolval = v;
				return cur;
			}
			static judge create_int(const sjtu::int2048 &v)
			{
				judge cur;
				cur.curkind = kind::Int;
				cur.intval = v;
				return cur;
			}
			static judge creat_float(double v)
			{
				judge cur;
				cur.curkind = kind::Float;
				cur.realval = v;
				return cur;
			}
			static judge creat_str(const std::string &v)
			{
				judge cur;
				cur.curkind = kind::Str;
				cur.sval = v;
				return cur;
			}
			static judge create_tuple(std::vector<judge> v)
			{
				judge cur;
				cur.curkind = kind::Tuple;
				cur.tupleval = v;
				return cur;
			}

		};

		std::string trans_int_to_string(const sjtu::int2048 &A);
		double trans_int_to_double(const sjtu::int2048 &A);
		long long trans_int_to_longlong(const sjtu::int2048 &A);
		sjtu::int2048 trans_bool_to_int2048(const judge &A);
		sjtu::int2048 to_int2048(const judge &A);
		double to_double(const judge &A);


		bool is_true(const judge &A);
		std::string displaying(const judge &A);
		judge basic_func(const std::string &name, std::vector<judge> &val);
		judge basic_name(const std::string &name, Python3Parser::TrailerContext *trailer);

		judge makeminus(const judge &A);
		judge makeplus(const judge &A);
		void float_division_mod(double a,double b,double &q,double &r);
		judge binary_op(const std::string &op, const judge &a, const judge &b);
		int compare(const judge &a, const judge &b);
		bool is_equal(const judge &a, const judge &b);
		
		std::unordered_map<std::string, judge> global_vari;
		std::vector<std::unordered_map<std::string, judge>> tot_frame;

		judge *find_variable(const std::string &name);
	    void define_or_assign(const std::string &name, judge val);
		judge eval_rhs(Python3Parser::TestlistContext *t);

		std::string adapt_to_string(const std::string &s);
		std::string deal_transform(const std::string &s);

		std::any visitFile_input(Python3Parser::File_inputContext *ctx) override;
		std::any visitExpr_stmt(Python3Parser::Expr_stmtContext *ctx) override;
		std::any visitStmt(Python3Parser::StmtContext *ctx) override;
		std::any visitAtom(Python3Parser::AtomContext *ctx) override;
		std::any visitAtom_expr(Python3Parser::Atom_exprContext *ctx) override;

		std::any visitFactor(Python3Parser::FactorContext *ctx) override;
		std::any visitTerm(Python3Parser::TermContext *ctx) override;
		std::any visitArith_expr(Python3Parser::Arith_exprContext *ctx) override;

		std::any visitComparison(Python3Parser::ComparisonContext *ctx) override;
		std::any visitNot_test(Python3Parser::Not_testContext *ctx) override;
		std::any visitAnd_test(Python3Parser::And_testContext *ctx) override;
		std::any visitOr_test(Python3Parser::Or_testContext *ctx) override;

		int judge_situation = 0;//1代表break 2代表continue 3代表return
		judge ret;

		std::any visitSuite(Python3Parser::SuiteContext *ctx) override;
		std::any visitIf_stmt(Python3Parser::If_stmtContext *ctx) override;
		std::any visitWhile_stmt(Python3Parser::While_stmtContext *ctx) override;
		std::any visitBreak_stmt(Python3Parser::Break_stmtContext *ctx) override;
		std::any visitContinue_stmt(Python3Parser::Continue_stmtContext *ctx) override;

		
		struct func
		{
			std::vector<std::string> para;
			std::vector<judge> defaults;
			Python3Parser::SuiteContext *suite;
		};
		std::unordered_map<std::string, func> f;

		std::any visitFuncdef(Python3Parser::FuncdefContext *ctx) override;
		std::any visitReturn_stmt(Python3Parser::Return_stmtContext *ctx) override;
		std::any visitTestlist(Python3Parser::TestlistContext *ctx) override;
		std::any visitFormat_string(Python3Parser::Format_stringContext *ctx) override;

};


#endif//PYTHON_INTERPRETER_EVALVISITOR_H
