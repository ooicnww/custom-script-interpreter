#include <string>
#include <vector>
#include <fstream>

#include <lib/interpreter.h>
#include <gtest/gtest.h>


std::string kUnreachable = "239";


TEST(IllegalOperationsSuite, TypeMixing) {
    std::vector<std::string> values = {
        "123",
        "\"string\"",
        "[1, 2, 3]",
        "function() end function",
        "nil"
    };

    for (size_t a = 0; a < values.size(); ++a) {
        for (size_t b = a + 1; b < values.size(); ++b) {
            // Шаг 1: собираем строку с кодом
            std::ostringstream code;
            code << "a = " << values[a] << "\n";
            code << "b = " << values[b] << "\n";
            code << "c = a + b\n";
            code << "print(239)  // unreachable\n";

            // Шаг 2: создаём из неё istringstream
            std::istringstream input(code.str());
            std::ostringstream output;

            // Шаг 3: interpret() должен вернуть false (т.к. a + b разных типов)
            ASSERT_FALSE( interpret(input, output) );

            // Шаг 4: в output не должно быть «239» и не должно попасть kUnreachable
            // (kUnreachable – ваша константа, обозначающая «эта строка не должна выполняться»)
            std::string outStr = output.str();
            ASSERT_FALSE( outStr.find("239") != std::string::npos );
            ASSERT_FALSE( outStr.ends_with(kUnreachable) );
        }
    }
}



TEST(IllegalOperationsSuite, ArgumentCountMismatch) {
    std::string code = R"(
        func = function(value) return 1 end function

        func(1, 2)

        print(239) // unreachable
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
    ASSERT_FALSE(output.str().ends_with(kUnreachable));
}
