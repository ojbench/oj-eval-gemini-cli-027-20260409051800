#include "Statement.hpp"

#include <iostream>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

RemStatement::RemStatement(std::string source) : Statement(std::move(source)) {}
void RemStatement::execute(VarState&, Program&) const {}

LetStatement::LetStatement(std::string source, std::string var, std::unique_ptr<Expression> expr)
    : Statement(std::move(source)), var_(std::move(var)), expr_(std::move(expr)) {}
void LetStatement::execute(VarState& state, Program&) const {
  state.setValue(var_, expr_->evaluate(state));
}

PrintStatement::PrintStatement(std::string source, std::unique_ptr<Expression> expr)
    : Statement(std::move(source)), expr_(std::move(expr)) {}
void PrintStatement::execute(VarState& state, Program&) const {
  std::cout << expr_->evaluate(state) << "\n";
}

InputStatement::InputStatement(std::string source, std::string var)
    : Statement(std::move(source)), var_(std::move(var)) {}
void InputStatement::execute(VarState& state, Program&) const {
  while (true) {
    std::cout << " ? ";
    std::string input;
    if (!std::getline(std::cin, input)) {
      break;
    }
    try {
      size_t pos;
      int val = std::stoi(input, &pos);
      if (pos != input.length()) {
        std::cout << "INVALID NUMBER\n";
        continue;
      }
      state.setValue(var_, val);
      break;
    } catch (...) {
      std::cout << "INVALID NUMBER\n";
    }
  }
}

EndStatement::EndStatement(std::string source) : Statement(std::move(source)) {}
void EndStatement::execute(VarState&, Program& program) const {
  program.programEnd();
}

GotoStatement::GotoStatement(std::string source, int line)
    : Statement(std::move(source)), line_(line) {}
void GotoStatement::execute(VarState&, Program& program) const {
  program.changePC(line_);
}

IfStatement::IfStatement(std::string source, std::unique_ptr<Expression> lhs, std::string op, std::unique_ptr<Expression> rhs, int line)
    : Statement(std::move(source)), lhs_(std::move(lhs)), op_(std::move(op)), rhs_(std::move(rhs)), line_(line) {}
void IfStatement::execute(VarState& state, Program& program) const {
  int lval = lhs_->evaluate(state);
  int rval = rhs_->evaluate(state);
  bool cond = false;
  if (op_ == "=") cond = (lval == rval);
  else if (op_ == "<") cond = (lval < rval);
  else if (op_ == ">") cond = (lval > rval);
  if (cond) {
    program.changePC(line_);
  }
}

IndentStatement::IndentStatement(std::string source) : Statement(std::move(source)) {}
void IndentStatement::execute(VarState& state, Program&) const {
  state.indent();
}

DedentStatement::DedentStatement(std::string source) : Statement(std::move(source)) {}
void DedentStatement::execute(VarState& state, Program&) const {
  state.dedent();
}

