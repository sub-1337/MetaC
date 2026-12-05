#include <catch2/catch_test_macros.hpp>
#include "../src/lexer.h"
#include <spdlog/spdlog.h>
#include <string>

TEST_CASE("basic test") {
    mc::lexer lex;
    auto res = lex.parse("let a = 10;");
    
    //spdlog::info(it.getValue<mc::str>());
    
    REQUIRE(res[0].type == mc::token_type::teminalNamed);
    REQUIRE(res[1].type == mc::token_type::object);
    REQUIRE(res[2].type == mc::token_type::set);
    REQUIRE(res[3].type == mc::token_type::constant);
    //spdlog::info((int)res[2].type);
}

TEST_CASE("semicolon splitted test") {
    mc::lexer lex;
    auto res = lex.parse("aaa ;");

    //spdlog::info(it.getValue<mc::str>());

    REQUIRE(res[0].type == mc::token_type::object);
    spdlog::info(std::any_cast<mc::str>(res[0].value));
    REQUIRE(res[1].type == mc::token_type::semicolon);
    
}

TEST_CASE("semicolon together test") {
    mc::lexer lex;
    auto res = lex.parse("aaa;");

    REQUIRE(res.size() == 2);
    REQUIRE(res[0].type == mc::token_type::object);
    REQUIRE(res[1].type == mc::token_type::semicolon);
}

//TEST_CASE("basic value test") {
//    mc::token token;
//    token.setValue(mc::token_type::teminal, mc::terminal::none);
//    if (token.type == mc::token_type::teminal)
//    {
//        auto val = token.getValue<mc::terminal>();
//        REQUIRE(val == mc::terminal::none);
//    }
//    else
//    {
//        FAIL("error - wrong type has set");
//    }
//}

//TEST_CASE("basic value test 2") {
//    mc::token token;
//    token.setValue(mc::token_type::teminal, mc::terminal::let);
//    if (token.type == mc::token_type::teminal)
//    {
//        auto val = token.getValue<mc::terminal>();
//        REQUIRE(val == mc::terminal::let);
//    }
//    else
//    {
//        FAIL("error - wrong type has set");
//    }
//}
//
//TEST_CASE("basic value test 3") {
//    mc::token token;
//    token.setValue(mc::token_type::object, mc::str("a"));
//    if (token.type == mc::token_type::object)
//    {
//        auto val = token.getValue<mc::str>();
//        REQUIRE(val == mc::str("a"));
//    }
//    else
//    {
//        FAIL("error - wrong type has set");
//    }
//}