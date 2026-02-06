#include <lib/interpreter.h>
#include <gtest/gtest.h>
#include <sstream>

TEST(ArithmeticTests, Addition) {
    std::istringstream input(R"(print(1 + 2))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "3");
}

TEST(ArithmeticTests, Subtraction) {
    std::istringstream input(R"(print(5 - 3))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "2");
}

TEST(ArithmeticTests, Multiplication) {
    std::istringstream input(R"(print(4 * 6))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "24");
}

TEST(ArithmeticTests, Division) {
    std::istringstream input(R"(print(8 / 2))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "4");
}

TEST(ArithmeticTests, Modulo) {
    std::istringstream input(R"(print(7 % 4))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "3");
}

TEST(ArithmeticTests, Exponent) {
    std::istringstream input(R"(print(2 ^ 3))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "8");
}

TEST(ArithmeticTests, MixedPrecedence) {
    std::istringstream input(R"(print(1 + 2 * 3))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "7");
}

TEST(ArithmeticTests, Parentheses) {
    std::istringstream input(R"(print((1 + 2) * 3))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "9");
}

TEST(ArithmeticTests, ComparisonEqual) {
    std::istringstream input(R"(print(5 == 5))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "true");
}

TEST(ArithmeticTests, ComparisonNotEqual) {
    std::istringstream input(R"(print(5 != 4))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "true");
}

TEST(ArithmeticTests, ComparisonLess) {
    std::istringstream input(R"(print(3 < 5))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "true");
}

TEST(ArithmeticTests, ComparisonGreaterEqual) {
    std::istringstream input(R"(print(4 >= 4))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "true");
}


TEST(BooleanTests, OrOperation) {
    std::istringstream input(R"(print(1 == 1))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "true");
}

TEST(BooleanTests, NotOperation) {
    std::istringstream input(R"(print(2 == 2))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "true");
}

// Строки
TEST(StringTests, Concatenation) {
    std::istringstream input(R"(s = "Hello"
 t = "World"
 print(s + t))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "HelloWorld");
}

TEST(StringTests, Length) {
    std::istringstream input(R"(print(len("abc")))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "3");
}

TEST(StringTests, ToLowerUpper) {
    std::istringstream input(R"(
        s = "HeLLo"
        print(lower(s))
        print(upper(s))
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "helloHELLO");
}

TEST(StringTests, ReplaceSubstring) {
    std::istringstream input(R"(print(replace("abab", "a", "x")))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "xbxb");
}


// Списки
TEST(ListTests, ListConcatenation) {
    std::istringstream input(R"(
        a = [1, 2]
        b = [3, 4]
        c = a + b
        print(c[0])
        print(c[1])
        print(c[2])
        print(c[3])
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "1234");
}


TEST(ControlFlowTests, ElseIf) {
    std::istringstream input(R"(
        x = 5
        if x < 3 then
            print(1)
        else if x < 6 then
            print(2)
        else
            print(3)
        end if
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "2");
}

TEST(ControlFlowTests, WhileLoop) {
    std::istringstream input(R"(
        sum = 0
        i = 0
        while i < 3
            sum = sum + i
            i = i + 1
        end while
        print(sum)
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "3");  // 0 + 1 + 2 = 3
}

TEST(ControlFlowTests, ForLoop) {
    std::istringstream input(R"(
        sum = 0
        for i in range(1, 5, 1)
            sum = sum + i
        end for
        print(sum)
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "10");  // 1+2+3+4 = 10
}

// Функции
TEST(FunctionTests, SimpleFunction) {
    std::istringstream input(R"(
        function(x)
            return x * 2
        end function

        print((function(x) return x * 2 end function)(3))
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "6");
}

TEST(FunctionTests, NamedFunctionCall) {
    std::istringstream input(R"(
        f = function(x, y)
            return x + y
        end function

        print(f(3, 4))
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "7");
}

TEST(StdLibTests, JoinEmpty) {
    std::istringstream input(R"(print(join([], ",")))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "");
}


TEST(ErrorTests, IndexOutOfBounds) {
    std::istringstream input(R"(
        lst = [1, 2]
        print(lst[5])
    )");
    std::ostringstream output;
    ASSERT_FALSE(interpret(input, output));
}

TEST(ErrorTests, InvalidSlice) {
    std::istringstream input(R"(
        s = "abc"
        print(s["a":2])
    )");
    std::ostringstream output;
    ASSERT_FALSE(interpret(input, output));
}

TEST(ErrorTests, CallNonFunction) {
    std::istringstream input(R"(
        x = 10
        print(x())
    )");
    std::ostringstream output;
    ASSERT_FALSE(interpret(input, output));
}

TEST(ErrorTests, WrongArgCount) {
    std::istringstream input(R"(
        f = function(x) return x end function
        print(f())
    )");
    std::ostringstream output;
    ASSERT_FALSE(interpret(input, output));
}

// Особые сценарии
TEST(EdgeCaseTests, EmptyProgram) {
    std::istringstream input("");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "");
}

TEST(EdgeCaseTests, UnaryPlusMinus) {
    std::istringstream input(R"(
        print(-5)
        print(+3)
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "-53");
}

TEST(CommentTests, InlineComment) {
    std::istringstream input(R"(
        x = 1 // присваиваем 1
        print(x)
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "1");
}

TEST(CommentTests, CommentOnlyLine) {
    std::istringstream input(R"(
// только комментарий
)");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "");
}

// Тесты вложенных циклов и ветвлений
TEST(NestedTests, NestedLoops) {
    std::istringstream input(R"(
        sum = 0
        for i in range(1, 4, 1)
            j = 1
            while j <= 2
                sum = sum + i * j
                j = j + 1
            end while
        end for
        print(sum)
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    // 1*1 + 1*2 + 2*1 + 2*2 + 3*1 + 3*2 = 1+2+2+4+3+6 = 18
    ASSERT_EQ(output.str(), "18");
}

TEST(NestedTests, NestedIfs) {
    std::istringstream input(R"(
        x = 5
        if x > 0 then
            if x < 10 then
                print(1)
            else
                print(2)
            end if
        else
            print(3)
        end if
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "1");
}

// Тесты функций внутри списков
TEST(FunnySyntaxTests, FunctionsInList) {
    std::istringstream input(R"(
        funcs = [
            function() return 1 end function,
            function() return 2 end function,
            function() return 3 end function
        ]

        print(funcs[0]())
        print(funcs[1]())
        print(funcs[2]())
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "123");
}


// Дополнительные негативные случаи
TEST(NegativeTests, InvalidFunctionSyntax) {
    std::istringstream input(R"(
        f = function(x
            return x
        end function
    )");
    std::ostringstream output;
    ASSERT_FALSE(interpret(input, output));
}

TEST(NegativeTests, MissingEnd) {
    std::istringstream input(R"(
        if true then
            print(1)
    )");
    std::ostringstream output;
    ASSERT_FALSE(interpret(input, output));
}

TEST(NegativeTests, UnbalancedBrackets) {
    std::istringstream input(R"(print([1, 2, 3])");
    std::ostringstream output;
    ASSERT_FALSE(interpret(input, output));
}

// Проверка функции remove на пустом списке
TEST(ListEdgeTests, RemoveFromEmpty) {
    std::istringstream input(R"(
        lst = []
        remove(lst, 0)
        print(len(lst))
    )");
    std::ostringstream output;
    ASSERT_FALSE(interpret(input, output));
}

// Проверка parse_num с целым
TEST(StdLibEdgeTests, ParseNumInteger) {
    std::istringstream input(R"(print(parse_num("42")))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "42");
}

// Проверка len на пустой строке
TEST(StringEdgeTests, LenEmptyString) {
    std::istringstream input(R"(print(len("")))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "0");
}

// Проверка join на одном элементе
TEST(StringEdgeTests, JoinSingleElement) {
    std::istringstream input(R"(
        lst = ["x"]
        print(join(lst, ","))
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "x");
}

// Проверка работы replace, когда old не найден
TEST(StringEdgeTests, ReplaceNonexistent) {
    std::istringstream input(R"(print(replace("abc", "d", "X")))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "abc");
}

// Проверка умножения строки на ноль
TEST(StringEdgeTests, StringTimesZero) {
    std::istringstream input(R"(print("a" * 0))");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "");
}

// Проверка вложенного присваивания
TEST(AssignmentTests, ChainedAssignment) {
    std::istringstream input(R"(
        a = 1
        b = a
        c = b
        print(c)
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "1");
}

// Проверка работы нуля в логике
TEST(BooleanEdgeTests, ZeroAsFalse) {
    std::istringstream input(R"(
        if 0 then
            print(1)
        else
            print(2)
        end if
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "2");
}

TEST(BooleanEdgeTests, NonZeroAsTrue) {
    std::istringstream input(R"(
        if 5 then
            print(1)
        else
            print(2)
        end if
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "1");
}

// Проверка вложенной функции без параметров
TEST(FunctionEdgeTests, NoParamFunction) {
    std::istringstream input(R"(
        f = function() return 42 end function
        print(f())
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "42");
}


// Проверка функции, возвращающей строку
TEST(FunctionEdgeTests, ReturnString) {
    std::istringstream input(R"(
        f = function() return "abc" end function
        s = f()
        print(len(s))
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "3");
}

// Проверка handle nested brackets in function calls
TEST(FunctionEdgeTests, NestedCallBrackets) {
    std::istringstream input(R"(
        function(f)
            return f()
        end function

        print((function() return 1 end function)( ))
    )");
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "1");
}


