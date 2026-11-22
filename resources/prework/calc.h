// 你需要提交这份代码
#pragma once

#include "visitor.h"

struct calculator : visitor {
  /// TODO: 完成所有需求
  std::any visit_num(num_node *ctx) override {
    return ctx -> number;
  }
  std::any visit_add(add_node *ctx) override {
    std::any l = visit(ctx->lnode);
    std::any r = visit(ctx->rnode);
    auto p = std::any_cast<long long>(&l);
    if(p) {
        auto q = std::any_cast<long long>(&r);
        return std::any(*p + *q);
    }
    else {
        auto t = std::any_cast<double>(&l);
        auto q = std::any_cast<double>(&r);
        return std::any(*t + *q);
    }
  }
  std::any visit_sub(sub_node *ctx) override {
    std::any l = visit(ctx->lnode);
    std::any r = visit(ctx->rnode);
    if(auto p = std::any_cast<long long>(&l)) {
        auto q = std::any_cast<long long>(&r);
        return std::any(*p - *q);
    }
    auto p = std::any_cast<double>(&l);
    auto q = std::any_cast<double>(&r);
    return std::any(*p - *q);
  }
  std::any visit_mul(mul_node *ctx) override {
    std::any l = visit(ctx->lnode);
    std::any r = visit(ctx->rnode);
    if(auto p = std::any_cast<long long>(&l)) {
        auto q = std::any_cast<long long>(&r);
        return std::any(*p * *q);
    }
    auto p = std::any_cast<double>(&l);
    auto q = std::any_cast<double>(&r);
    return std::any(*p * *q);
  }
  std::any visit_div(div_node *ctx) override {
    std::any l = visit(ctx->lnode);
    std::any r = visit(ctx->rnode);
    if(auto p = std::any_cast<long long>(&l)) {
        auto q = std::any_cast<long long>(&r);
        return std::any(*p / *q);
    }
    auto p = std::any_cast<double>(&l);
    auto q = std::any_cast<double>(&r);
    return std::any(*p / *q);
  }
  ~calculator() override = default;
};
